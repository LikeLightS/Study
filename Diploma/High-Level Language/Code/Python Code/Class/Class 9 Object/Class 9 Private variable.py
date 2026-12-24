class Employee:
    def __init__(self,name,department,salary):
        self.__name=name # Make private using __
        self.__department=department
        self.__salary=salary

    def get__name(self):
        return self.__name
    
    def set__name(self,name):
        self.__name = name
    
    def get__salary(self):
        return self.__salary
    
    def set__salary(self,salary):
        self.__salary = salary

    def getDetails(self):
        print("{:10s}{:12s}{:8.2f}".format(self.__name,self.__department,self.__salary))

e1=Employee("Rock","Marketing",4000)
e1.getDetails()
e1.__name="John" # Cant access private, create a variable
print(e1.__name) 
e1.getDetails()
print("\n=====Getter and setter======\n")
print(e1.get__salary)
e1.set__name("John")
e1.set__salary(-2000)
e1.getDetails()