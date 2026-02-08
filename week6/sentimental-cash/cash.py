def main():
    cents = get_input()

    # calculate the quaters
    quaters = calculate_quaters(cents)
    cents = cents - (quaters * 25)

    # calculate the dimes
    dimes = calculate_dimes(cents)
    cents = cents - (dimes * 10)

    # calculate the nickels
    nickels = calculate_nickels(cents)
    cents = cents - (nickels * 5)

    # calculate the pennies
    pennies = calculate_pennies(cents)
    cents = cents - (pennies * 1)

    # sum the total of quaters, dimes, nickels and pennies
    total = quaters + dimes + nickels + pennies

    print(total)


def get_input():
    while True:
        try:
            change = float(input("change owed: "))

            if change >= 0:
                return change * 100
            else:
                print("Please enter a number above 0")
        except ValueError:
            print("Please enter a positive number")


def calculate_quaters(cents):
    # calculate how many quaters should be given to the customer
    quaters = 0
    while cents >= 25:
        quaters += 1
        cents -= 25

    return quaters  # return quaters


def calculate_dimes(cents):
    # calculate how many dimes should be given to the customer
    dimes = 0
    while cents >= 10:
        dimes += 1
        cents -= 10
    return dimes  # return dimes


def calculate_nickels(cents):
    # calculate how many quaters should be given to the customer
    nickels = 0
    while cents >= 5:
        nickels += 1
        cents -= 5
    return nickels  # return nickels


def calculate_pennies(cents):
    # calculate how many quaters should be given to the customer
    pennies = 0
    while cents >= 1:
        pennies += 1
        cents -= 1
    return pennies  # return nickels


if __name__ == "__main__":
    main()
