def chooseString(prompt, options):

    for i, option in enumerate(options, 1):
        print(f"({i}) {option}")

    while True:
        consoleInput = input(f"{prompt}: ").strip()

        if consoleInput.isdigit():
            choice = int(consoleInput)
            if 1 <= choice <= len(options):
                print()
                return options[choice - 1]
