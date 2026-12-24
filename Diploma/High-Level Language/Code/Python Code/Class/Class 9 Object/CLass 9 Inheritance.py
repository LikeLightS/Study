class Chair:
    def __init__(self, height, width):
        self.height=height
        self.width=width
    def __str__(self):
        return "Height = " + str(self.height) + "\nWidth = " + str(self.width)
    
class Bench(Chair): # Inheritance
    def __init__ (self, height, width, legs):
        Chair.__init__(self, height, width) # Inheritance
        self.legs=legs
    
    def __str__(self): # Overriding function
        return Chair.__str__(self) + "\nLeg number = " + str(self.legs)
    
bench = Bench(30, 80, 4)
print(bench)