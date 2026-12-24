import random
# Question a
def maskString(stringy):
    vowel=["a","e","i","o","u"]
    for i in vowel:
        stringy=(stringy.lower()).replace(i,"*")
    return stringy

print(maskString("I dont know oh"))

# Question b
def idkWhat(text):
    lists=[]
    lists.append(text[:5])
    lists.append(text[len(text)-5:])
    lists.append("".join([text[i] for i in range(len(text)) if i%2!=0]))
    return lists

print(idkWhat("abcdefghijklmnop"))

# Question c
def acceptsString(aString):
    aString=str(aString)
    lists=[]
    counter=0
    while (counter<3):
        rando=random.randint(0,len(aString)-1)
        car=aString[rando]
        if car not in lists:
            lists.append(car)
            counter+=1
    return lists

print(acceptsString("Whatsgoingon"))