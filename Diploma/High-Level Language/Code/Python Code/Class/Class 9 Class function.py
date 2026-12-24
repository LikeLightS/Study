class Employee:
    incrementRate=0.01
    def __init__(self,name,department=None,salary=0):
        self.name=name
        self.department=department
        self.salary=salary
    
    def updateSalary(self):
        self.salary += self.salary * Employee.incrementRate

    def details(self):
        print("{:10s}{:4.2f}{:10.2f}".format(self.name, self.incrementRate, self.salary))

    @classmethod # Class function. The above is object function
    def changeRate(cls,newRate):
        cls.incrementRate = newRate # Can change global variable
        cls.salary = newRate #This create new variable called salary, it does not have access to object salary.

emp1=Employee("Rock","Marketing",4000)
emp2=Employee("Pepper","R&D",3500)
emp3=Employee("Kelly","IT",3000)

Employee.changeRate(0.20)
print("Increment Rate = 0.20")
print(emp1.incrementRate, emp2.incrementRate)

emp1.changeRate(0.5)
print("IncementRate variable =",Employee.incrementRate)
print("Increment Rate = 0.5")
print(emp1.incrementRate, emp2.incrementRate)