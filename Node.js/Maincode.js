/**
 * DATABASE TRANSACTION SYSTEM - Main Logic
 * Student IDs: s11259020 & s11259021
 */

// 1. Database State Initialization
let dbState = {
    // Corrected structure: Array of user objects
    users: [
        { id: 1, name: 'Alice', balance: 1000.00, points: 50 },
        { id: 2, name: 'Bob', balance: 0.00, points: 0 },
        { id: 3, name: 'Charlie', balance: 45000.00, points: 1200 },
        { id: 4, name: 'David', balance: 500.00, points: 10 }
    ],
    limit: 100000.00,
    transactions: []
};

// Global variable to track the active user session (Default: David)
let currentUser = dbState.users.find(u => u.id === 4);

/**
 * Update UI Elements with Current User Data
 */
function updateUI() {
    document.getElementById('view-balance').innerText = `$${currentUser.balance.toLocaleString('en-US', {minimumFractionDigits: 2})}`;
    document.getElementById('view-points').innerText = currentUser.points.toLocaleString();
    
    // Dynamically update the balance label name
    const balanceLabel = document.getElementById('label-balance');
    if (balanceLabel) balanceLabel.innerText = `Current Balance (${currentUser.name})`;
    
    renderLedger();
}

/**
 * Switch Active User Session
 * @param {string} id - The User ID from the dropdown
 */
function switchUser(id) {
    const selectedId = parseInt(id);
    const user = dbState.users.find(u => u.id === selectedId);
    
    if (user) {
        currentUser = user;
        log('SYSTEM', `Session switched to User: ${user.name} (ID: ${user.id})`);
        updateUI();
    }
}

/**
 * System Console Logger
 */
function log(type, message) {
    const container = document.getElementById('console-logs');
    if(!container) return;
    const time = new Date().toLocaleTimeString('en-GB', { hour12: false });
    const p = document.createElement('p');
    
    let color = "text-green-400"; // Default INFO/SYSTEM
    if (type === 'SQL') color = "text-blue-400";
    if (type === 'WARN') color = "text-yellow-400";
    if (type === 'ERROR') color = "text-red-400";

    p.className = `${color} mb-1`;
    p.innerHTML = `[${time}] ${type}: ${message}`;
    container.appendChild(p);
    
    // Auto-scroll to bottom
    const scrollBox = container.parentElement;
    scrollBox.scrollTop = scrollBox.scrollHeight;
}

/**
 * Execute Payment Transaction
 */
function handleExecuteTx() {
    const merchantSel = document.getElementById('sel-merchant');
    const merchant = merchantSel.options[merchantSel.selectedIndex].text;
    const multiplier = parseFloat(merchantSel.value);
    const amount = parseFloat(document.getElementById('inp-amount').value);
    const pointsUsed = parseInt(document.getElementById('inp-use-points').value) || 0;

    if (amount <= 0 || isNaN(amount)) return alert("Amount must be greater than 0");
    if (pointsUsed > currentUser.points) return alert("Insufficient reward points");

    log('INFO', `Request: PAY ${merchant.split(' ')[0]} $${amount} (User: ${currentUser.name})`);

    const discount = pointsUsed / 100; // Point conversion logic
    const finalAmount = amount - discount;

    // ACID: Isolation & Consistency Check (Credit Limit)
    if (currentUser.balance + finalAmount > dbState.limit) {
        log('ERROR', `SQL_ABORT: Credit Limit Exceeded for ${currentUser.name}.`);
        alert("Transaction Failed: Over Credit Limit!");
        return;
    }

    log('SQL', 'BEGIN TRANSACTION;');
    
    // Reward Logic: 1% * Merchant Multiplier
    const pointsEarned = Math.floor(amount * 0.01 * multiplier);
    
    // Atomic State Update
    currentUser.balance += finalAmount;
    currentUser.points = (currentUser.points - pointsUsed) + pointsEarned;

    const txId = "TX-" + Math.floor(Math.random() * 900000 + 100000);
    dbState.transactions.push({
        id: txId,
        userId: currentUser.id, // Store which user made the TX
        merchant: merchant,
        gross: amount,
        final: finalAmount,
        earned: pointsEarned,
        used: pointsUsed
    });

    log('SQL', `INSERT INTO Transactions VALUES ('${txId}', ${currentUser.id}, ${finalAmount.toFixed(2)}, 'Paid');`);
    log('SQL', `UPDATE Users SET balance = ${currentUser.balance.toFixed(2)}, points = ${currentUser.points} WHERE id = ${currentUser.id};`);
    log('SQL', 'COMMIT;');
    log('INFO', `Status: Success [${txId}]`);

    updateUI();
}

/**
 * Handle Transaction Rollback
 */
function handleRefund(txId) {
    const txIndex = dbState.transactions.findIndex(t => t.id === txId);
    if (txIndex === -1) return;
    const tx = dbState.transactions[txIndex];

    // Find the original owner of this transaction
    const owner = dbState.users.find(u => u.id === tx.userId);

    log('WARN', `REFUND_START: Target ${txId} (Owner: ${owner.name})`);
    log('SQL', 'BEGIN COMPENSATING_TX;');

    // Revert state for the owner
    owner.balance -= tx.final;
    owner.points = (owner.points + tx.used) - tx.earned;

    log('SQL', `UPDATE Transactions SET status = 'Refunded' WHERE id = '${txId}';`);
    log('SQL', `UPDATE Users SET balance = ${owner.balance.toFixed(2)} WHERE id = ${owner.id};`);
    log('SQL', 'COMMIT;');
    log('INFO', 'Database State Restored Successfully.');

    // Remove from ledger after rollback
    dbState.transactions.splice(txIndex, 1); 
    updateUI();
}

/**
 * Render Transaction Ledger (Filtered for Active User)
 */
function renderLedger() {
    const list = document.getElementById('ledger-list');
    list.innerHTML = '';
    
    // Only show transactions belonging to the current user
    const userTransactions = dbState.transactions.filter(tx => tx.userId === currentUser.id);
    
    userTransactions.slice().reverse().forEach(tx => {
        const div = document.createElement('div');
        div.className = "border-2 border-black p-4 bg-white neo-brutalism mb-4";
        div.innerHTML = `
            <div class="flex justify-between items-start">
                <div>
                    <span class="bg-black text-white text-[9px] px-1 font-bold">${tx.id}</span>
                    <p class="font-bold text-xs mt-1">Merchant: ${tx.merchant}</p>
                </div>
                <p class="font-black text-red-600">-$${tx.final.toFixed(2)}</p>
            </div>
            <div class="flex gap-2 mt-2">
                <span class="status-tag bg-[#bef264]">Earned: +${tx.earned}</span>
                <span class="status-tag bg-[#fca5a5]">Used: -${tx.used}</span>
            </div>
            <button onclick="handleRefund('${tx.id}')" class="w-full mt-3 bg-red-500 text-white border-2 border-black font-bold py-1 text-[10px] uppercase hover:bg-red-700 transition">
                Rollback / Refund
            </button>
        `;
        list.appendChild(div);
    });
}

// Simulated Administrative Controls
function simulateRaceCondition() {
    log('ERROR', `CRITICAL: Race condition detected on User_ID ${currentUser.id}. Deadlock risk.`);
}

function simulateChainCancel() {
    log('WARN', 'CASCADING_ROLLBACK: Reverting distributed point chain.');
}

// Initial Boot
updateUI();