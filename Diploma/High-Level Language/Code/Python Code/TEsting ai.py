import random

print(random.randint(1,10)) # 1 ~ 10
print(random.randrange(1,10)) # 1 ~ 9
print(random.randrange(1,10,2)) # 1, 3, 5, 7, 9

print(3-2/3*3)

numberList=[1,2,3,4,5,6,7,8]

evenList =[]
evenList = list(filter(lambda x:x%2==0, numberList))
print(evenList)

squareList = []
squareList = list(map(lambda x:int(x), numberList))
print(squareList)

number = 12
number = bin(number)
number = number.replace("0b", "")

dec = 0
for i in range(0, len(number)):
    if (int(number[i]) == 1):
        dec += 2**(len(number)-i-1)

print((dec))

with open ("testing.txt","w") as file1:
    file1.write("Weeeeeeeeeeeeeeeee\n")
    file1.write("aihsckbsdjfkdk\n")

with open ("testing.txt", "r") as file1:
    print(file1.readline(100))
    print(file1.readlines(100))

file1 = open("testing.txt", "a")
file1.write("IWAFKji")
file1.close()

file1 = open("testing.txt", "w")
file1.write("IWAFKji")
file1.close()