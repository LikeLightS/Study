import Class4function

Class4function.display()
print(Class4function.sum(5,9))
print(Class4function.sum("A","B"))
print("The sum is",Class4function.printList(1,2,3,4))
print(Class4function.totalAverage(1,2,3,4,5))
print(Class4function.displays("Monday","Friday"))

num=10 # Global variable
def f1():
    # global num , this will make num become global
    num=5 # Local variable. If got function inside, it is enclosing variable
    print(num)

f1()
print(num) # Print 10

def add(x,y): return x+y
def sub(x,y): return x-y
def mul(x,y): return x*y
def div(x,y): return x/y

def arithmetric(func,x,y):
    return func(x,y)

f1,f2 = add,sub
x,y=5,2
print(arithmetric(f1,x,y))
print(arithmetric(f2,x,y))
print(arithmetric(mul,x,y))
print(arithmetric(div,x,y))