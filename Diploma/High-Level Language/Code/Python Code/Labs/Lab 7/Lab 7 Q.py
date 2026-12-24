import random

# Question 1
word=input("Enter word with upper and lowercase: ")
upperWord=[]
lowerWord=[]
for i in list(word):
    if i.isupper():
        upperWord.append(i)
    else:
        lowerWord.append(i)

newWord="".join(lowerWord+upperWord)
print(newWord)

#Question 2
string1=input("Characters: ")
string2=input("String: ")
flag=True
for i in list(string1):
    if string2.find(i)==-1:
        flag=False
        break
if flag==True:
    print("Yes")
else:
    print("No")

#Question 3
string1=input("String to be inserting: ")
string2=input("String: ")
index=len(string2)//2
front=string2[:index]
back=string2[index:]
string2=front+string1+back
print(string2)

#Question 4
words=input("Word: ")
if len(words)%2!=0:
    index=int(len(words)/2)
    print(words[index])
else:
    index=len(words)//2
    print(words[index-1:index+1])

#Question 5
words=[]
for i in range(5):
    words.append(input(f"Enter word {i+1}:"))
long=words[0]
if long<words[1]:
    long=words[1]
if long<words[2]:
    long=words[2]
if long<words[3]:
    long=words[3]
if long<words[4]:
    long=words[4]
print("Longest word is",long)

# Question 6
word=input("Enter a word:")
N=random.randint(0,len(word))
parts=word.partition(word[N])
newWord=parts[0]+parts[1]*N+parts[2]
print (newWord)