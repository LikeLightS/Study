import random
'''
tuplea=("*")*10
tupleb=()
for i in range(2,12,2):
    tupleb+=(i,)
print(tupleb)
tuplec=('a','b','c','d','e','f','g')

min=int(input("Enter the minimum:"))
max=int(input("Enter the maximum:"))
tuple2=()
for i in range(min,max+1):
    tuple2+=(i,)
print(tuple2)

set1={1}
set1.pop()
for i in range(5):
    integer=int(input("Enter an integer:"))
    set1.add(integer)
sum=0
for i in range(len(set1)):
    sum+=set1.pop()
print("Average =",sum/5)
'''
setnum1=int(input("Enter the number of number in first set:"))
setnum2=int(input("Enter the number of number in second set:"))
set1={1}
set2={1}
set1.pop()
set2.pop()
for i in range(setnum1):
    set1.add(random.randint(1,20))
for i in range(setnum2):
    set2.add(random.randint(1,20))

print("Numbers in first set =",set1)
print("Numbers in second set =",set2)

print("Question a:",set1.intersection(set2))
print("Question b:",set1 ^ set2)
print("Question c:",set1.difference(set2))
set3=set1.union(set2)
print("Question d:",set3)
set4=set1
set5=set2
print("Question e:",set4,",",set5)

#Pastyear
#Apr22 4a
set1={'Steve','Tony','Peter','Bruce','Natasha','Clint'}
set2={'Peter','Thor','Stephen','Bruce'}

setSame=set1.intersection(set2)
setAll=set1.union(set2)
setNoRepeat=set1 ^ set2
print(setSame)
print(setAll)
print(setNoRepeat)

