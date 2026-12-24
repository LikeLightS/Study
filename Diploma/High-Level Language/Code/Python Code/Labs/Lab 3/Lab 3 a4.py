num1=int(input("Enter the first positive integers: "))
num2=int(input("Enter the second positive integers: "))
if num1%num2 == 0: 
    print(num1,"is the factor of",num2)
else:
    print(num1, "is not the factor of",num2)

if num2%num1==0:
    print(num2,"is the factor of",num1)
else:
    print(num2,"is not the factor of",num1)