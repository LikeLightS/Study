
num1 = [i for i in range(1,5)]
num2 = [i*i for i in range(10) if i%2==0] # Even square
num3 = [(i,j) for i in range(1,4) for j in range(1,3)] # Nested loop, inside is tuple because "()"
print(num1)
print(num2)
print(num3)

print("\n=====Other ways======")
data1=list("Creatinglist")
num4=list(range(5))
print(data1)
print(num4)

print("\n=====Append=====")
list1=[2,6,4]
print(list1)
num=int(input("Enter a number:"))
list1.append(num)
print(list1)

print("\n=====Accessing=====")
print('List[index]:', list1[-1])  #'-' means last element of the list

print("\n=====Slicing=====")
list1=[i for i in range(0,10)]
print(list1)
print(list1[2:5])
print(list1[1:7:2])
print(list1[-1:-5:-1])

print("\n=====+ & extend=====")
list1=list2=[1,2,3,4]
list3=list1+list2
list2.extend(list1)
print(list3)
print(list2)

print("\n=====Slicing=====")
list1=[1,2,3,4]
list2=[5,6,7,8]
list1[1:]=list2[:3] #1 element from left, 3 from right
print(list1)
print(list2)

print("\n=====Multiply=====")
names=["Lianne","Fong"]
names=names*3
print(names)
names[:2]=["wow"]*3
print(names)

print("\n=====Delete=====")
print(list1)
del list1[:2]
print(list1)
del list1[:] #Delete whole
print(list1)

print("\n=====2D List=====")
num=[[1,2,3],[4,5,6,7],[8,9]]
for i in range(len(num)):
    for j in range(len(num[i])):
        print(num[i][j],end=" ")
    print()
'''
print("\n=====3D list=====")
list1=[]
list1.append([]) # [[  ]]
list1.append([]) # [ [] , [] ]
list[0].append(10) # [ [10] , [] ]
list1[0].append([]) # [ [10,[]] , [] ]
list2=[[],[[],[]]] # If you know how many list
'''

print("\n=====Function with list=====")
nums = [16,2,56,7,32,58,11,18]
print(len(nums))
print(max(nums))
print(sorted(nums))
print(list(reversed(nums))) #print in reverse
nums.sort()
print(nums)
nums.sort(reverse=True)
print(nums)

print("\n=====List's Function=====")
nums = [1,2,2,1,3,5,4,3,1,1,5,2,2]
print(nums.count(1)) #count number of 1
nums.remove(1) # remove the first 1
print(nums)
print(nums.index(3),nums.index(3,5)) # print the index, second arguement is starting index
 
print(nums.pop()) # remove the back and print
print(nums.pop(4)) # remove and print based on index
print(nums.pop(-2))
print(nums)
nums.reverse() #reverse
print("After reverse",nums)

nums.sort()
print("Sort:",nums)
nums.sort(reverse=True)
print("Reverse Sort:", nums)

print("\n=====Key=====")
names=["Lianne","Fong","Teo","Shuen"]
print("Orginal:",names)
names.sort(key=len) #Sort based on word length
print("Sort based on len:",names)

print("\n=====Sort dict with key=====")
employees=[{"name":"Teo","Age":21},
           {"name":"Lianne","Age":29},
           {"name":"Fong","Age":25},
           {"name":"Shuen","Age":18}]
def get_name(employees):
    return employees.get("name")

employees.sort(key=get_name)
for i in employees:
    print(i)
print()
def get_age(employees):
    return employees.get("Age")
employees.sort(key=get_age)
for i in employees:
    print(i)

print("\n=====Unpacking list=====")
num=[1,2,3,4,5]
x,*y,z=num
print(x,y,z)
