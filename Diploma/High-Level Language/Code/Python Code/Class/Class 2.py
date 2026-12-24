a=b=c=1
student=False
names=["John","Peter","Carmen"] #list
odds = (1,3,5,7,9) #tuple - immuatable
days = {"Mon":0,"Tue":1,"Wed":3} #dictionaries

toLoop = True
num=int(toLoop) #print 1
x=0
toStop=bool(x) #print False
# 0 is False, any other number is True

d = 123_456_789 #easy to read
print(d)
print(5/2)
print(5//2) #Round down number 2
print(int(5/2)) # 2
print(-7/4) # -1.75
print(-7//4) # -2
print(int(-7/4)) # -1

m = 12345678.87654321
n = 123456789123456789.987654321 #Switched to 1.2345e + 17
print(m)
print(n)

s1 = 'Happy'
s2 = 'Not happy'
s3 = """This keeps the 
format of the code 
in print."""
s4 = "This symbol allows string\
    to continue"
print(s1 * 3)
print(s1+s2)

# Test come out
s7=chr(98) # ASCII Code
n=ord(s7)
print("s7 = ",s7, "n = ",n)

p,q = 1,2
list1=[1,2,3]
list2=[1,2,3] # They are not same, they point to different memory
print(list1 is list2) # False
list2=list1
print(list1 is list2) # True
print(id(p),id(q))
print(id(list1[0]),id(list2[1]))
print(id(list2[0]),id(list2[1])) # All 1 have the same memory address, all 2 have the same as well

list3=[1,2,3,4]
tuple1=tuple(list3) # Convert data type
set1=set(tuple1)
list2=list(set1)


#String formatiing. Good for repeating
name='Ales'
college='Inti'
age=19
print("{} is {} years old".format('Alex',19)) # The string will go to the {}
print("{0} is {1} years old".format(name,age))
print("{0} is {1} years old. {0} is {2} student".format(name,age,college))
print("{n} is {a} years old. {n} is {c} studnet".format(n=name,a=age,c=college)) 
print(f'you name is {name:>10s}')

#Spacing, s = string, d = decimal, f = float
# Allignment < - left, > - right, ^ - center (String default is left align)
# Number should be right align
print("{0:10s}{1:>8s}{2:>10s}".format("Name","Age","Score"))
print("{0:>10s}{1:8d}{2:>10.2f}".format("Peter",18,2.3456)) # {10.2f}means 10 spaces including 2 decimal
print("{0:^10s}{1:8d}{2:>010.2f}".format("James",20,89)) #{010.2f} will add "0" including 2 f
print("{0:<10s}{1:8d}{2:>010d}".format("Carl",17,89))
print("{0:<10s}{1:8d}{2:>010d}".format("Carl",17,89))
