# for i in range(numOfList-counter, numOfList)
name="Peter Pan"
for c in name:
    print(c)

for i in range(5): #0,1,2,3,4
    print(i)

for i in range(1, 10): # start from 1, end before 10
    print (i)

for i in range (1,11,2): # start from 1, end before 11, increment by 2
    print (i)

for i in range(-5,-1): #-5,-4,-3,-2
    print(i)

while True:
    print("Hello")
    break 

sum=0
for i in range(1,11):
    if i%2==0:
        continue # Skip the current loop
    sum+=i

i = 1
for i in range(i,5):
    print("i =",i)
    break
else: print ("Loop not interrupted") # Print if the for done all loop

for i in [1,2,3]: # Nested loop
    for j in [4,5,6]:
        print(i,j)

for i in range(2,10):
    print("\n")
    for j in range (1,13):
        print("{:<5d}{:<5s}{:<5d}{:<5s}{:<5d}".format(i,"x",j,"=",i*j))

for i in range(1,10): #Break out of nested loop
    for j in range (1,10):
        if i*j==10:
            stopLoop=True
            break
    if stopLoop==True:
        break