/**
 * DATABASE TRANSACTION SYSTEM - Main Logic
 * Student IDs: s11259020 & s11259021
 */

// =======================
// 1. Database State
// =======================
let dbState = {
    users: [
        { id: 1, name: 'Alice', balance: 1000.00, points: 50 },
        { id: 2, name: 'Bob', balance: 0.00, points: 0 },
        { id: 3, name: 'Charlie', balance: 45000.00, points: 1200 },
        { id: 4, name: 'David', balance: 500.00, points: 10 }
    ],
    transactions: []
};

// Default active user
let currentUser = dbState.users.find(u => u.id === 4);

// =======================
// 2. UI Update
// =======================
function updateUI() {
    document.getElementById('view-balance').innerText =
        `$${currentUser.balance.toFixed(2)}`;
    document.getElementById('view-points').innerText =
        currentUser.points;

    const label = document.getElementById('label-balance');
    if (label) label.innerText = `Current Balance (${currentUser.name})`;

    renderLedger();
}

// =======================
// 3. Switch User
// =======================
function switchUser(id) {
    const user = dbState.users.find(u => u.id === parseInt(id));
    if (!user) return;

    currentUser = user;
    log('SYSTEM', `Session switched to ${user.name}`);
    updateUI();
}

// =======================
// 4. Logger
// =======================
function log(type, msg) {
    const box = document.getElementById('console-logs');
    if (!box) return;

    const p = document.createElement('p');
    const time = new Date().toLocaleTimeString();

    let color = 'text-green-400';
    if (type === 'SQL') color = 'text-blue-400';
    if (type === 'WARN') color = 'text-yellow-400';
    if (type === 'ERROR') color = 'text-red-400';

    p.className = color;
    p.innerText = `[${time}] ${type}: ${msg}`;
    box.appendChild(p);

    box.parentElement.scrollTop = box.parentElement.scrollHeight;
}

// =======================
// 5. Execute Transaction
// =======================
function handleExecuteTx() {
    const sel = document.getElementById('sel-merchant');
    const merchant = sel.options[sel.selectedIndex].text;
    const multiplier = parseFloat(sel.value);

    const amount = parseFloat(document.getElementById('inp-amount').value);
    const pointsUsed = parseInt(document.getElementById('inp-use-points').value) || 0;

    if (isNaN(amount) || amount <= 0)
        return alert("Invalid amount");

    if (pointsUsed > currentUser.points)
        return alert("Not enough points");

    const discount = pointsUsed / 100;
    const finalAmount = amount - discount;

    // ❌ CONSISTENCY CHECK
    if (currentUser.balance < finalAmount) {
        log('ERROR', `SQL_ABORT: Insufficient balance for ${currentUser.name}`);
        alert("Transaction Rejected: Insufficient Balance");
        return;
    }

    log('SQL', 'BEGIN TRANSACTION;');

    // Snapshot BEFORE
    const prevBalance = currentUser.balance;
    const prevPoints = currentUser.points;

    // Reward
    const pointsEarned = Math.floor(amount * 0.01 * multiplier);

    // Atomic update
    currentUser.balance -= finalAmount;
    currentUser.points = currentUser.points - pointsUsed + pointsEarned;

    const txId = "TX-" + Math.floor(Math.random() * 900000 + 100000);

    dbState.transactions.push({
        id: txId,
        userId: currentUser.id,
        merchant,
        gross: amount,
        final: finalAmount,
        earned: pointsEarned,
        used: pointsUsed,

        balanceBefore: prevBalance,
        balanceAfter: currentUser.balance,
        pointsBefore: prevPoints,
        pointsAfter: currentUser.points
    });

    log('SQL', `INSERT INTO Transactions VALUES ('${txId}', ${currentUser.id});`);
    log('SQL', `UPDATE Users SET balance=${currentUser.balance}, points=${currentUser.points};`);
    log('SQL', 'COMMIT;');

    log('INFO', `Transaction SUCCESS (${txId})`);
    updateUI();
}

// =======================
// 6. Refund / Undo
// =======================
function handleRefund(txId) {
    const idx = dbState.transactions.findIndex(t => t.id === txId);
    if (idx === -1) return;

    const tx = dbState.transactions[idx];
    const owner = dbState.users.find(u => u.id === tx.userId);

    log('WARN', `UNDO ${txId}`);
    log('SQL', 'BEGIN COMPENSATING TRANSACTION;');

    // Restore state
    owner.balance += tx.final;
    owner.points = owner.points + tx.used - tx.earned;

    log('SQL', `UPDATE Users SET balance=${owner.balance}, points=${owner.points};`);
    log('SQL', 'COMMIT;');

    dbState.transactions.splice(idx, 1);
    updateUI();
}

// =======================
// 7. Ledger
// =======================
function renderLedger() {
    const list = document.getElementById('ledger-list');
    list.innerHTML = '';

    dbState.transactions
        .filter(tx => tx.userId === currentUser.id)
        .slice()
        .reverse()
        .forEach(tx => {
            const div = document.createElement('div');
            div.className = "border p-3 mb-2";

            div.innerHTML = `
                <b>${tx.id}</b> - ${tx.merchant}<br>
                Amount: -$${tx.final.toFixed(2)}<br>
                Balance: ${tx.balanceBefore} → ${tx.balanceAfter}<br>
                Points: ${tx.pointsBefore} → ${tx.pointsAfter}<br>
                <button onclick="handleRefund('${tx.id}')">Refund</button>
            `;
            list.appendChild(div);
        });
}

// =======================
// 8. Init
// =======================
updateUI();
