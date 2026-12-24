class Food:
    def __init__(self, name, details, price):
        self.name=name
        self.details=details
        self.price=price

    def __str__(self):
        return self.name+" - "+self.details+" (RM "+self.price+")"