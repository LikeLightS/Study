import random

print(min('a','b','c')) #Based on ASCII
print(sum([1,2,3]))
list1 = [1,3,-5,5,7,-7,9]
print(sum(list1)/len(list1))

def isPositive (n):
    return n>0

positiveNumber=filter(isPositive,list1) #filter require 2 arguement, function and element. It will filter element based on the function
for i in positiveNumber:
    print(i)

print(random.randint(1,10),end="-")
print (random.randrange(1,11,2),end=",")

#random.seed(2) #Same random number??

x =12
print(x, "is even?",(lambda num:num%2==0)(x))

#lambda often used in filter
usingLambda = filter(lambda n:n>0,list1)
print(usingLambda[1])

message="Welcome to this class."
print(message[0:5])
print(message[::2]) #jump 2