# Question 1
money=0
for i in range(10):
    for j in range(12):
        money+=2000
    money*=1.03
    print("In year",i,"Bank = RM{:0.2f}".format(money))

# Question 2
num=1
total=0
counter=1
while True:
    num=int(input("Enter a integer: "))
    if num<=0: 
        break
    total+=num
    counter+=1
print("Sum of all number entered:",total)
print("Average is",total/counter)

# Question 3
number3=int(input("Enter a positive integer: "))
countQ3=0
temp=number3
while int(temp)>0:
    temp/=10
    countQ3+=1
print(number3,"have",countQ3,"digits.")

# Question 4
sentence=input("Enter a sentence:")
letter=input("Enter a letter:")
for i in sentence:
    count =0
    if i==letter:
        count+=1
print(letter,"occurs in the sentence for",count,"times.")

# Question 5
num=[]
for i in range(5):
    num.append(int(input("Input integer number",i+1,": ")))
for i in range(5):
    if num[i]>0:
        print("The factor of",num[i],"is",end=" ")
        for j in range(num[i]):
            if num[i]%j==0:
                print(j,end=" ")


