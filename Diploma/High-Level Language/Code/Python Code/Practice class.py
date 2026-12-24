class person:
    def __init__(self, name, age):
        self.__name=name
        self.__age=age

    def get_name(self):
        return self.__name
    def get_age(self):
        return self.__age
    
    def set_name(self, name):
        self.__name = name
    def set_age(self,age):
        self.__age=age

class job:
    def __init__(self, person, salary):
        self.__person=person
        self.__salary=salary

    def get_person(self):
        return self.__person
    def get_salary(self):
        return self.__salary
    
    def set_person(self, person):
        self.__person = person
    def set_salary(self,salary):
        self.__salary=salary

firstPerson = person("Marcus", 20)
personsJob = job(firstPerson, 2800)
print(personsJob.get_person().get_name())
personsJob.get_person().set_age(22)
print(personsJob.get_person().get_age())


class hand:
    def __init__(self, fingerList):
        self.__fingerList=fingerList
    def get_list(self):
        return self.__fingerList
    def set_list(self, fingerList):
        self.__fingerList=fingerList

class finger:
    def __init__(self,size):
        self.__size=size
    def get_size(self):
        return self.__size
    def set_size(self, size):
        self.__size=size

aHand = [finger(5), finger(6),finger(7),finger(6),finger(4)]
leftHand = hand(aHand)
print(leftHand.get_list()[2].get_size())