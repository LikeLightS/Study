class Employee:
    incrementRate=0.01
    def __init__(self,name,department=None,salary=0): # Overloading constructor
        self.name=name
        self.department=department # Default argument
        self.salary=salary # Default argument (Must start from right side)
    
    def updateSalary(self):
        self.salary += self.salary * Employee.incrementRate

emp1=Employee("Rock","Marketing",4000)
emp2=Employee("Pepper","R&D",3500)
emp3=Employee("Kelly","IT",3000)
empList=[emp1,emp2,emp3]

emp2.incrementRate=0.5 # Can assign any variable into 1 object / change value in 1 object
# Employee.incrementRate=0.5 is used to change the value for all object
for emp in empList:
    emp.updateSalary()
    print("{:10s}{:4.2f}{:10.2f}".format(emp.name, emp.incrementRate, emp.salary))
