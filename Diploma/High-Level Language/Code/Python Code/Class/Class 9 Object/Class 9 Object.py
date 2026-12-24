class Student:
    pass

class Employee:
    def __init__(self,name,salary):
        self.name=name
        self.salary=salary
    def __str__(self):
        return 'Name:'+self.name+'\tSalary:'+str(self.salary)

s1=Student()
s1.name="Haresh"
s1.age=21
s1.id="J001"

s2=Student()
s2.name="Ibrahim"
s2.cid="xxxx-xx-xxxx"
print(s1.name,s1.age,s1.id)

e1=Employee("Harest",1200.50)
print(e1)