class emp:
    pass # Do nothing. Used if implimenting function in future

class employee:
    rate=0.1
    def __init__(self,age,name="Unknown",salary=0): #Constructor
        self.name=name
        self.age=age #Private variable
        self.__salary=salary #Private variable

    def increment(self):
        self.__salary+=self.__salary*employee.rate #Can use self.rate, but its only for 1 object.
    @staticmethod
    def staticFunction(age):
        if age>40:return "Old"
        elif age>30: return "Hmm"
        else: return "Young"

    def __str__(self):
        return "Name: "+self.name+"\tSalary = RM"+str(self.__salary)

print("=====Without initialization=====")
emp1=emp()
emp1.name="Darren" #Object/instant variable
emp1.age=29
print(emp1) #Prints location
print(emp1.name,emp1.age)

print("\n=====With initialization=====")
employee1=employee(29,"Micheal",2000)
employee2=employee(29)
print(employee1)
print(employee2)

print("\n=====Class variables=====")
employee1.increment()
employee.rate=0.55
print(employee1)
employee1.increment()
print(employee1)
print("Rate =",employee.rate)

print("\n=====Static function=====") #Can called by class and object
print(employee1.staticFunction(employee1.age))
print(employee.staticFunction(45))

print("\n=====Private variable=====")
employee2.__salary=5000
print("Attempt to modify. Salary = RM",employee2.__salary) #Cant modify the value
print("Actual value\t",employee2)

class student:
    def __init__(self,name,age,subject="None"):
        self.__name=name
        self.__age=age
        self.__subject=subject

    def set__age(self,age):
        self__age=age

    def set__subject(self,subject):
        self__age=subject

    def get__age(self):
        return self.__age

    def get__subject(self):
        return self.__subject
    
    def printDetails(self):
        return "Name: "+self.__name+"\tAge: "+str(self.__age)+"\tSub: "+self.__subject

print("\n=====Getter n Setter=====")
stud1=student("Solou",18,"Stupuud")
print(stud1.printDetails())
stud1.set__age(200)
stud1.set__subject("Smarter")
print(stud1.printDetails())
print(stud1.get__age())
