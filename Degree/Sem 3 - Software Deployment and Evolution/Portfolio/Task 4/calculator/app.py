def main():
    print("Python Calculator")
    while True:
        try:
            a = float(input("Enter first number: "))
        except ValueError:
            print("Invalid input. Try again.")
            continue

        op = input("Enter operator (+, -, *, /): ")
        try:
            b = float(input("Enter second number: "))
        except ValueError:
            print("Invalid input. Try again.")
            continue

        match op:
            case '+':
                result = a + b
            case '-':
                result = a - b
            case '*':
                result = a * b
            case '/':
                if b != 0:
                   result = a / b
                else:
                    print("Error: Division by zero")
                    continue 
            case _:
                print("Invalid operator. Use +, -, *, or /.")
                continue

        print(f"Result: {result}\n")
        con = input("Do you want to continue? (y/n)")
        if con == "n": break
        else: continue

    print("Thank you for using the Calculator")

if __name__ == "__main__":
    main()
