class Room:
    def __init__ (self,name,capacity,price):
        self.name=name
        self.capacity=capacity
        self.price=price

    def __str__(self):
        return self.name + " (RM "+str(self.price) + ")"