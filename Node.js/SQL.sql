CREATE TABLE Users (
    user_id INT PRIMARY KEY,
    username VARCHAR(50) NOT NULL,
    balance DECIMAL(10, 2) DEFAULT 0.00,      -- 現金餘額
    current_points INT DEFAULT 0,             -- 持有總點數
);


CREATE TABLE Transactions (
    transaction_id INT PRIMARY KEY,
    user_id INT NOT NULL,
    amount DECIMAL(10, 2) NOT NULL,           -- 交易金額 (正數為消費，負數為還款/退款)
    
    -- 核心狀態機：Pending (授權中) -> Paid (已結算) -> Voided (取消) -> Refunded (退款)
    status VARCHAR(20) CHECK (status IN ('Pending', 'Paid', 'Voided', 'Refunded')) NOT NULL,
    
    -- 點數變化
    -- 正數：獲得點數 (例如消費回饋)
    -- 負數：使用點數 (例如點數折抵)
    point_change INT DEFAULT 0,
    
    -- 追溯欄位：如果是退款(Refund)或取消(Void)，這裡要填寫原始交易的 ID
    source_transaction_id INT DEFAULT NULL,
    
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    
    FOREIGN KEY (user_id) REFERENCES Users(user_id),
    FOREIGN KEY (source_transaction_id) REFERENCES Transactions(transaction_id)
);