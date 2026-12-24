orderList = [["Big","Chocolate","Oreo cookies",3,18.20],["Regular","Chocolate","Jelly",5,24.50],["Big","Chocolate","Oreo cookies",7,50.00]]
salesTotalPrice=0
print("Sales:")
print("-"*75)
print("{:15s}{:15s}{:15s}{:>15s}{:>15s}".format("items","Size","Topping","Quantity sold","Subtotal"))
print("-"*75)
for salesFlavor in ["Chocolate","Vanilla"]:
    count=0
    for salesSize in ["Big","Regular"]:
        countTopping=0
        if count==0:
            count+=1
            print("{:15s}{:15s}".format(salesFlavor,salesSize),end="")
        else:
            print("{:15s}{:15s}".format("",salesSize),end="")
        for salesTopping in ["Strawberry","Oreo cookies","Jelly"]:
            if countTopping==0:
                countTopping+=1
                print("{:15s}".format(salesTopping),end="")
            else:
                print("{:15s}{:15s}{:15s}".format("","",salesTopping),end="")
            itemTotalQuantity=0
            itemTotalPrice=0
            for i in range(len(orderList)):
                if orderList[i][0]==salesSize and orderList[i][1]==salesFlavor and orderList[i][2]==salesTopping:
                    itemTotalQuantity += orderList[i][3]
                    itemTotalPrice += orderList[i][4]
                    salesTotalPrice += orderList[i][4]
            print("{:>15d}{:>15.2f}".format(itemTotalQuantity,itemTotalPrice))
print("-"*75)
print("{}{:>70.2f}".format("Total", salesTotalPrice))
print("="*75)