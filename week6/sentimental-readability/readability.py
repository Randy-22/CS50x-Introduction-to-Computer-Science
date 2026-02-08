def main():
    # get user input
    text = input("Text: ")

    # count letters
    letters, words, sentences = count_letters(text), count_words(text), count_sentences(text)

    # compute the formula
    L = (letters / words) * 100
    S = (sentences / words) * 100

    index = round(0.0588 * L - 0.296 * S - 15.8)

    # check the grade
    if index < 1:
        print("Before Grade 1")
    elif index > 16:
        print("Grade 16+")
    else:
        print(f"Grade {index}")


def count_letters(text):
    letters = 0
    for i in text:
        if i.isalpha():
            letters += 1
    return letters


def count_words(text):
    words = text.split()
    return len(words)


def count_sentences(text):
    sentences = 0
    for i in text:
        if i in [".", "?", "!"]:
            sentences += 1
    return sentences


if __name__ == "__main__":
    main()
