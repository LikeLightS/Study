class Item:
    total = 0
    def __init__ (self, name, price):
        self.name=name
        self.price=price

class Order (Item):
    def __init__(self, name, price, quantity):
        Item.__init__(self, name, price)
        self.quantity=quantity

    def itemTotal(self):
        return self.price * self.quantity

class Bill(Order):
    def __init__(self, name, price, quantity):
        Order.__init__(self, name, price, quantity)

    def billTotal(self):
        total = self.itemTotal()
        return total

one = Bill("Salad",3.90,3)
two = Bill("Pizza",12.50,4)
three = Bill("Spaghetti",16.90, 2)

print(one.billTotal() + two.billTotal() + three.billTotal())

class Item():
def __init__(self,name, price):
self.name = name
self.price = price


# class Order(Item):
# def __init__(self, item, quantity):
# super().__init__(item.name, item.price)
# self.quantity = quantity

# def itemTotal(self):
# return self.price * self.quantity


# class Bill():
# def __init__(self, orderList = []):
# self.orderList = orderList

# def billTotal(self):
# total = 0

# for order in self.orderList:
# total += order.itemTotal()

# return total

# items = []
# for i in range(3):
# name = input(f"Enter the name of item {i + 1} : ")
# price = float(input(f"Enter the price of item {i + 1} : "))
# quantity = int(input(f"Enter the quantity of item {i + 1} : "))
# item = Item(name, price)
# order = Order(item, quantity)
# items.append(order)

# for i, order in enumerate(items, 1):
# print(f"\nOrder {i} \nItem: {order.name}\nQuantity: {order.quantity}\nTotal: {order.itemTotal():.2f}\n")

# bill = Bill(items)
# total_bill = bill.billTotal()
# print(f"\nTotal bill amount: {total_bill:.2f}")