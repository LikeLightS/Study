class Employee:
    def __init__(self,name,performance,salary):
        self.name=name
        self.performance=performance
        self.salary=salary
    
    def getBonus(self):
        return self.bonus(self.performance)*self.salary

    @staticmethod
    def bonus(performance):
        if performance > 0.2: return 3
        elif performance > 0.1: return 2
        else: return 1

print("Number of months for bonus is",Employee.bonus(0.18)) #Static can be access using "Employee" or object
e1=Employee("Jack",0.28,4000)
print(e1.name,"received",e1.bonus(0.28),"month bonus") # Using object to access gives the same output
print("The bonus amount is RM",e1.getBonus())