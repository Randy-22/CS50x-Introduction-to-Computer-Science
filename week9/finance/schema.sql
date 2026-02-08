CREATE TABLE user_cash (
    user_id INTEGER NOT NULL,
    amount REAL NOT NULL,
    FOREIGN KEY(user_id) REFERENCES users(id)
);

CREATE TABLE user_stocks (
    user_id INTEGER NOT NULL,
    stock_symbol TEXT NOT NULL,
    stock_name TEXT NOT NULL,
    number_shares INTEGER NOT NULL,
    price REAL NOT NULL,
    total_value REAL GENERATED ALWAYS AS (price * number_shares) VIRTUAL,
    FOREIGN KEY(user_id) REFERENCES users(id)
);

CREATE TABLE history (
    id INTEGER,
    user_id INTEGER NOT NULL,
    stock_symbol TEXT NOT NULL,
    stock_name TEXT NOT NULL,
    shares INTEGER NOT NULL,
    price REAL NOT NULL,
    action TEXT NOT NULL,
    transacted TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY(id),
    FOREIGN KEY(user_id) REFERENCES users(id)
);


INSERT INTO user_cash (user_id, amount)
VALUES (1, 20000.409);

INSERT INTO user_cash (user_id, amount)
VALUES (2, 21000.409);

INSERT INTO user_cash (user_id, amount)
VALUES (3, 41000.409);
