import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    # lookup user balance
    user = db.execute("SELECT * FROM user_cash WHERE user_id = ?", session["user_id"])
    balance = user[0]["amount"]

    # lookup user transactions
    info = db.execute("SELECT * FROM user_stocks WHERE user_id = ?", session["user_id"])

    # calculate total portfolio value
    total_price = 0
    for row in info:
        total_price += row["total_value"]

    return render_template("index.html", info=info, amount=usd(balance), total_value=usd(total_price), usd=usd)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        # validations
        if not symbol:
            return apology("Please provide an input for stock symbol")

        try:
            shares = int(shares)
            if shares <= 0:
                return apology("Shares must be a positive integer")
        except (ValueError, TypeError):
            return apology("Invalid number of shares")

        # lookup the share price
        stock = lookup(symbol)

        # if stock symbol is invalid
        if stock is None:
            return apology("Stock symbol does not exist")

        # calculate the total cost
        total_cost = stock["price"] * shares

        # check the users cash balance
        user = db.execute("SELECT * FROM user_cash WHERE user_id = ?", session["user_id"])

        # check if the user has enough balance
        if user[0]["amount"] < total_cost:
            return apology("Not Enough balance", 400)

        # update the user's balance
        user[0]["amount"] -= total_cost

        db.execute("UPDATE user_cash SET amount = ? WHERE user_id = ?",
                   user[0]["amount"], session["user_id"])

        existing = db.execute("SELECT * FROM user_stocks WHERE user_id = ? AND stock_symbol = ?",
                               session["user_id"], stock["symbol"])

        # check if the user already owns the stock
        if existing:
            db.execute(
                "UPDATE user_stocks SET number_shares = number_shares + ? WHERE user_id = ? and stock_symbol = ?",
                shares, session["user_id"], stock["symbol"])
        else:

            # update the user_stock table
            db.execute("INSERT INTO user_stocks (user_id, stock_symbol, stock_name, number_shares, price) VALUES (?, ?, ?, ?, ?)",
                       session["user_id"], stock["symbol"], stock["name"], shares, stock["price"])

            print(session["user_id"], stock["symbol"],
                  stock["name"], shares, stock["price"])

        # record transaction information
        db.execute(
            "INSERT INTO history (user_id, stock_symbol, stock_name, shares, price, action) VALUES (?, ?, ?, ?, ?, ?)", session["user_id"], stock["symbol"], stock["name"], shares, stock["price"], "buy")

        # show a success message
        flash("Shares successfully purchased", "success")
        return redirect("/")

    return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    info = db.execute("SELECT * FROM history WHERE user_id = ?", session["user_id"])

    return render_template("history.html", info=info, usd=usd)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    if request.method == "POST":
        symbol = request.form.get("symbol")

        if not symbol:
            return apology("Please provide an input")

        # lookup the stock
        stock = lookup(symbol)

        if stock is None:
            return apology("Stock symbol does not exist")

        # id the stock is found return a page that have the information
        return render_template("quoted.html", stock=stock)

    # if GET request, show the form
    return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":
        # get the username, password and validate them
        username = request.form.get("username")
        if not username:
            return apology("Username required", 400)

        password_1 = request.form.get("password")
        password_2 = request.form.get("confirmation")

        if not password_1 or not password_2:
            return apology("Both password fields are required", 400)

        if password_1 != password_2:
            return apology("Password does not match", 400)

        hash_pw = generate_password_hash(password_2)

        # check if the user is in the database
        existing = db.execute("SELECT * FROM users WHERE username = ?", username)
        if existing:
            return apology("User already exit", 400)

        # if not in the database
        new_user = db.execute("INSERT INTO users (username, hash) VALUES (?, ?)", username, hash_pw)

        # also create an account for the user with balance of 0
        db.execute("INSERT INTO user_cash (user_id, amount) VALUES (?, ?)", new_user, 10000)

        # return to the login page if all credentials matches
        flash("Registration successful! Please Login.", "success")
        return redirect("/login")

    # if a get request is being used
    return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    stocks = db.execute("SELECT * FROM user_stocks WHERE user_id = ?", session["user_id"])

    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        # validations
        if not symbol:
            return apology("Please provide an input for stock symbol")
        symbols = []
        for stock in stocks:
            symbols.append(stock["stock_symbol"])

        try:
            shares = int(shares)
            if shares <= 0:
                return apology("Shares must be a positive integer")
        except (ValueError, TypeError):
            return apology("Invalid number of shares")

        # lookup the share price
        stock = lookup(symbol)
        if stock is None:
            return apology("Stock symbol does not exist")

        # check if user owns the stock
        existing = db.execute(
            "SELECT * FROM user_stocks WHERE user_id = ? AND stock_symbol = ?",
            session["user_id"], stock["symbol"]
        )

        if not existing or existing[0]["number_shares"] < shares:
            return apology("You do not own enough shares of this stock")

        # calculate earnings from sale
        total_value = stock["price"] * shares

        # update user balance (add money back)
        user = db.execute(
            "SELECT * FROM user_cash WHERE user_id = ?", session["user_id"])
        new_balance = user[0]["amount"] + total_value
        db.execute("UPDATE user_cash SET amount = ? WHERE user_id = ?",
                   new_balance, session["user_id"])

        # update or delete stock row
        if existing[0]["number_shares"] == shares:
            db.execute("DELETE FROM user_stocks WHERE user_id = ? AND stock_symbol = ?",
                       session["user_id"], stock["symbol"])
        else:
            db.execute("UPDATE user_stocks SET number_shares = number_shares - ? WHERE user_id = ? AND stock_symbol = ?",
                       shares, session["user_id"], stock["symbol"])

        # log transaction in history
        db.execute(
            "INSERT INTO history (user_id, stock_symbol, stock_name, shares, price, action) VALUES (?, ?, ?, ?, ?, ?)",
            session["user_id"], stock["symbol"], stock["name"], shares, stock["price"], "sell"
        )

        flash("Stocks successfully sold!", "success")
        return redirect("/")

    return render_template("sell.html", stocks=stocks)


@app.route("/add", methods=["GET", "POST"])
@login_required
def add():
    if request.method == "POST":
        amount = request.form.get("amount")

        # validation
        try:
            amount = int(amount)
            if amount <= 0:
                return apology("Amount must be a positive integer")
        except (ValueError, TypeError):
            return apology("Invalid Amount")

        # update existing balance
        db.execute("UPDATE user_cash SET amount = amount + ? WHERE user_id = ?",
                   amount, session["user_id"])

        flash("Amount successfully added!", "success")
        return redirect("/")

    return render_template("add.html")
