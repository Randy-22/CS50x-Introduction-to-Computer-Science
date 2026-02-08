def main():
    # get input
    height = get_input()

    # print bricks
    for i in range(height):
        spaces = height - i - 1
        bricks = i + 1

        print_bricks(spaces, bricks)


def get_input():
    while True:
        try:
            height = int(input("Height: "))

            if 1 <= height <= 8:
                return height
            else:
                print("Enter a number between 1 and 8")
        except ValueError:  # checks if the value is an integer
            print("Please enter an Interger")


def print_bricks(spaces, bricks):
    # print spaces
    for _ in range(spaces):
        print(" ", end="")

    # print bricks
    for _ in range(bricks):
        print("#", end="")

    # print a new line
    print()


if __name__ == "__main__":
    main()
