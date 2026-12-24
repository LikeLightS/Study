class CelestialObject:
    def __init__ (self, name, width):
        self.__name=name
        self.__width=width
    
    def get_name(self):
        return self.__name
    def get_width(self):
        return self.__width
    
    def set_name(self,name):
        self.__name=name
    def set_width(self,width):
        self.__width=width

class Planet:
    def __init__ (self, celestial_object, num_of_moons):
        self.__celestial_object=celestial_object
        self.__num_of_moons=num_of_moons

    def get_celestial_object(self):
        return self.__celestial_object
    def get_num_of_moons(self):
        return self.__num_of_moons
    
    def set_celestial_object(self, celestial_object):
        self.__celestial_object=celestial_object
    def set_num_of_moons(self, num_of_moons):
        self.__num_of_moons=num_of_moons

solar_system=[Planet(CelestialObject("Earth",1000),1),Planet(CelestialObject("Venus",1000),0),Planet(CelestialObject("Mercury",1500),0),Planet(CelestialObject("Mars",2500),2)]
print(solar_system[1].get_celestial_object().get_name())