// Mô phỏng Database dựa trên file Excel của bạn
let users = [
    { user_id: 4, username: 'David', balance: 500.00, current_points: 10 },
    {user_id: 3, username: 'Charlie', balance: 45000.00, current_points: 1200},
    {user_id: 2, username: 'Bob', balance: 0.00, current_points: 0},
    {user_id: 1, username: 'Alice', balance: 1000.00, current_points: 50}
];

function pay(userId, amount) {
    console.log(`\n> Processing: PAY, User: ${userId}, Amount: ${amount}`);
    let user = users.find(u => u.user_id === userId);
    
    // Logic: 1% points
    let points = Math.floor(amount * 0.01); 
    
    console.log("[SQL] START TRANSACTION;");
    user.balance += amount;
    user.current_points += points;
    
    console.log(`[SQL] UPDATE Users SET balance = ${user.balance}, points = ${user.current_points} WHERE id = ${userId};`);
    console.log("[SQL] COMMIT;");
    console.log(`[INFO] Transaction completed. New Balance: $${user.balance}`);
}

// try running the pay function
pay(4, 300.00);