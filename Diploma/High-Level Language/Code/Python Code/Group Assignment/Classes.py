from datetime import datetime

class Food: # DK what I surpose to do
    def __init__(self, name, details, price): #?? What do i do
        self.name=name
        self.details=details
        self.price=price

    def __str__(self):
        return self.name+" - "+self.details+" (RM "+self.price+")"
    
class Receipt:
    now = datetime.now()
    orderNum = 1
    def __init__(self):
        self.orderNo = Receipt.orderNum
        self.date = Receipt.now.strftime("%d/%m/%Y %H:%M:%S") # WHY %d blue color?
        self.total = 0 #Reset total
        self.foodItems=[] #create empty list for food item?
        Receipt.orderNum += 1

    # Add item into receipt from ordering
    def addItem(self, item, quantity): # Done?
        counter = 0
        for listing in self.foodItems: # Record once for same order
            if (str(item).startswith(listing[0].name)):
                quantity += listing[1] # Total quantity
                del self.foodItems[counter] # Delete old foodItems
            counter += 1

        subtotal = float(item.price)*quantity  # Calculate subtotal # Why the .price gray?
        self.foodItems.append([item, quantity, subtotal])

    def printReceipt(self): # Done?
        sumOfSubtotal=0
        print("-"*60)
        print("Uncle Roger Chicken".center(35))
        print("-"*60)
        print("Date:",self.date)
        print("Order No:",self.orderNo)
        print("-"*60)
        print("{:<30s}{:>10s}{:>20s}".format("Meal","Quantity","Subtotal"))
        print("-"*60)
        for item in self.foodItems: # Each item is [Food class(name,detail,price),quantity, subtotal]
            print("{:<30s}{:>10d}{:>20.2f}".format(item[0].name,item[1],item[2])) # Why .name gray?
            sumOfSubtotal+=item[2]
        print("-"*60)
        sumOfSubtotal = "{:.2f}".format(sumOfSubtotal)
        print("{}{}{}{:0s}".format("Total", " "*(61-len("Total RM")-len(sumOfSubtotal)),"RM",sumOfSubtotal))
        print("="*60)