def display():
    print("Hello")

def sum(x, y):
    return x+y

def printList(*series): #variable-length argument (Creates a tuple)
    sum = 0
    for i in series:
        sum += i
    return sum

def totalAverage(*data):
    total=count=0
    for item in data:
        total+=item
        count+=1
    average=total/count
    return total,average #tuple

def displays(s1,s2):
    def display1(first):
        print(first)
    def display2(second):
        print(second)
    display1(s1)
    display2(s2)

def f1():
    num=5
    print(num)