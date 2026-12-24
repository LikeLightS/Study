def display():
    print("Hello")

def sum(x, y):
    return x+y

def printList(*series): #variable-length argument (Creates a tuple)
    sum = 0
    for i in series:
        print(i, end=" + ")
        sum += i
    print(sum)