#Question 5
def perfectNumber(integer):
    sumOfFactor=0
    for i in range(1, integer):
        if integer%i==0:
            if i!=1:
                print(" + ",end="")
            print(i,end="")
            sumOfFactor+=i

    print(" =",sumOfFactor)
    return (integer==sumOfFactor)

integer = int(input("Enter an integer: "))
if (perfectNumber(integer)):
    print("It is a perfect number.")
else:
    print("It is not a perfect number.")

#Question 6
def takeString(theString):
    upper=0
    lower=0
    digit=0
    for i in theString:
        if (i.isdigit()):
            digit+=1
        elif (i.islower()):
            lower+=1
        elif (i.isupper()):
            upper+=1
        else:
            print(end="")
    return [upper,lower,digit]

theString=input("Enter a string: ")
list = takeString(theString)
print("Number of uppercase letter =",list[0])
print("Number of lowercase letter =",list[1])
print("Number of digit =",list[2])