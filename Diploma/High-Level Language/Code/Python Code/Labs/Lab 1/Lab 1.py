#LAB 1 - Input & Output
#Question 1
print("This","\t\is","my","\t'first'",'"Python"',"\tprogram",sep='\n')
print ("""
This
\t\is
my
\t'first'
"Python"
\tprogram
""")

#Question 2
length = int(input("Enter the length of the rectangle: "))
width = int(input("Enter the width of the rectangle: "))
print("The area of the rectangle with width",width,"and height",length,"is",length*width)

#Question 3
value= float(input("Enter a value in centimeters: "))
print ("The value in inches is",value/2.54)

#Question 4
loanAmmount = int(input("Enter the loan ammount: $"))
interestRate = int(input("Enter the interest rate in %: "))
paybackYear = int(input("Enter the payback period: "))
print("The loan interest to the bank is = $",loanAmmount*interestRate/100*paybackYear)
print("The monthly interest is $", (loanAmmount+(loanAmmount*interestRate/100*paybackYear))/paybackYear/12)

#Replace?
loan = int(input("Enter the loan amounts : "))
interest = int(input("Enter the interest rate : "))
year = int(input("Enter the payback year : "))

loanInterest = float(loan*(interest/100)*year)
monthlyPay = float((loan + loanInterest)/ (year*12))

print(f"The monthly payment to the bank is {monthlyPay:.2f}")