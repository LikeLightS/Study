
# Question 1
def aFunction(integer):
    isEven=lambda integer:integer%2==0
    isPositive=lambda integer:integer>0
    isOne=lambda integer:-10<integer<10
    if (isEven(integer)):
        print ("Even")
    else:
        print ("Odd")
    if (isPositive(integer)):
        print("Positive number")
    else:
        print("Not positive number")
    if (isOne(integer)):
        print("Its only 1 digit")
    else:
        print("More than 1 digit.")

integer = int(input("Enter an integer: "))
aFunction(integer)


# Question 2
def f1 (numYear,monthDeposit,yearRate):
    def f2(numYear,monthDeposit,yearRate):
        yearDeposit=monthDeposit*12
        balance=0
        for i in range(numYear):
            
            print("{:<10d}{:>10.2f}{:>10.2f}{:>10.2f}".format(i+1,balance,yearDeposit,balance+yearDeposit),end="")
            balance+=yearDeposit
            interestAmm=balance*yearRate/100
            balance+=+interestAmm
            print(f"{interestAmm:>10.2f}{balance:>10.2f}")
    print("{:<10s}{:>10s}{:>10s}{:>10s}{:>10s}{:>10s}".format("Year","B/F Balance","Deposit","Total","Interest","Balance"))
    f2(numYear,monthDeposit,yearRate)

monthDeposit=int(input("Monthly deposit amount: RM"))
yearRate=int(input("Yearly interest rate: "))
numYear=int(input("Number of year: "))
f1(numYear,monthDeposit,yearRate)


#Question 3
listing=[]
lambda height,weight:weight/height/height
lambda n1,n2: n2-n1 if ((n2-n1)>0) else n1-n2
lambda n1,n2: n1 if (n1>n2) else n2
for x in listing:
    lambda x:x if (x%2==0) else None
#filter(lambda x: x if x%2==0)