sum=0
for i in range(10):
    num=int(input("Enter an integer: "))
    sum+=num
    if sum>=100:
        break
print("The sum is",sum)