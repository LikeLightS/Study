from datetime import datetime

class Bill:
    count = 1
    with open ("123/Bill.txt","r") as billFile:
        for line in billFile:
            count += 1
    def __init__(self):
        self.id = ("B"+str(Bill.count))
        self.date = datetime.now().strftime("%d-%m-%Y %H:%M")
        self.room_Charge = 0
        self.roomItems = []

    def addRoom(self, room, quantity, night):
        roomStrip = str(room).strip()
        roomSplit = roomStrip.split(" ")
        room_Type = roomSplit[0]
        room_Price = roomSplit[2].strip(")")
        room_Price = float(room_Price)

        room_Subtotal = "{:,.2f}".format(float(room_Price) * float(quantity) * float(night))
        add_List = [room_Type,room_Price,quantity,night,room_Subtotal]
        self.roomItems.append(add_List)
        self.room_Charge = self.room_Charge + float(room_Subtotal.replace(",",""))
    
    def serviceCharge(self):
        return "{:,}".format(round(self.room_Charge / 10, 2))

    def taxCharge(self):
        return "{:,}".format(round(self.room_Charge * 6 / 100, 2))
    
    def totalCharge(self):
        service_Charge = float(str(self.serviceCharge()).replace(",",""))
        tax_Charge = float(str(self.taxCharge()).replace(",",""))
        return "{:,.2f}".format(self.room_Charge + service_Charge + tax_Charge)

    def printInvoice(self):
        room_Charge_Format = "{:,.2f}".format(self.room_Charge)
        room_Charge_Width = 80-len(str(room_Charge_Format))
        service_Charge_Width = 80-len(self.serviceCharge())
        tax_Charge_Width = 80-len(self.taxCharge())
        total_Charge_Width = 80-len(self.totalCharge())
        print("--------------------------------------------------------------------------------")
        print("Invoice".center(80))
        print("--------------------------------------------------------------------------------")
        print("{:4}{:0}".format("Date: ",self.date))
        print("{:4}{:0}".format("Bill No: ",self.id))
        print("--------------------------------------------------------------------------------")
        print("{:0}{:>19}{:>19}{:>19}{:>19}".format("Type","Price","Quantity","Nights","Subtotal"))
        print("--------------------------------------------------------------------------------")
        for item in self.roomItems:
            print("{:0}{:>19}{:>19}{:>19}{:>19}".format(item[0],item[1],item[2],item[3],item[4]))
        print("--------------------------------------------------------------------------------")
        print("{:<{}}{:>0}".format("Room Charge",room_Charge_Width,room_Charge_Format))
        print("{:<{}}{:>0}".format("Service Charge (10%)",service_Charge_Width,self.serviceCharge()))
        print("{:<{}}{:>0}".format("Tax (6%)",tax_Charge_Width,self.taxCharge()))
        print("--------------------------------------------------------------------------------")
        print("{:<{}}{:>0}".format("Total",total_Charge_Width,self.totalCharge()))
        print("================================================================================")
