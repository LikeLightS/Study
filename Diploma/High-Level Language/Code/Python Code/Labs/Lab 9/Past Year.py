# Aug2021 Q4a
#i
values = list(range(1,21))
print(values)

#ii
print(values[::2])

#iii
temp = values[:10]
print(temp)

#iv
values[-5:] = [0,0,0,0,0]
print(values)

# Jan22 Q4a
nameList=[]
scoreList=[]
for i in range(5):
    nameList.append(input("Enter name: "))
    scoreList.append(int(input("Enter score: ")))
totalScore=0
for i in range(5):
    print (nameList[i],"\t",scoreList[i])
    totalScore+=scoreList[i]
print("Total score is",totalScore)

# Apr22 4b
scores=[]
for i in range(5):
    scores.append(input("Enter a number: "))
scores[0]=10
del scores[2]
number=int(input("Enter a number to be removed: "))
del scores[number]
'''
scores.insert(0,10)
scores.pop(2)
print(scores)
number = int(input("Enter a number to removed from list: "))
scores.remove(number)
print(scores)
'''

#Aug22 3a
temps=[70.0,90.2,83.5,73.6,92.2,69.1,86.7]
sumOfTemps=0
for i in range(len(temps)):
    sumOfTemps += temps[i]
averageTemps=sumOfTemps/len(temps)

belowAverage=list(filter(lambda x:x<averageTemps,temps))
aboveAverage=list(filter(lambda x:x>averageTemps,temps))

aboveAverage.sort()
print(aboveAverage)

#Aug22 c
num=[5,0,-4,8,3,-7,4,-8,1,6]
evenNum=list(filter[lambda x:x%2==0,num])
print(evenNum)