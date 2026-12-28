mode = input("Enter operating mode: ")

match mode:
    case "manual" | "man":
        print("Manual mode activated.")
    case "automatic" | "auto":
        print("Automatic mode activated.")
    case "off" | "shutdown":
        print("System switched off.")
    case _:
        print("Invalid operating mode.")

