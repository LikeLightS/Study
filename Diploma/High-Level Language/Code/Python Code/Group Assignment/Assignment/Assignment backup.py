def orderFunction(quantityInStore):

    while True: #Loop until 0, 1, or 2 is selected
        print("Choice of cup size:","1. Regular","2. Big",sep="\n")
        cupSizeChoice=input("Enter your choice(0 to cancel): ")
        if (cupSizeChoice=="0"):
            print("Order is cancelled.")
            return 0 #Exit the function
        elif (cupSizeChoice=="1" or cupSizeChoice=="2"):
            if (cupSizeChoice=="1"):
                cupSize = "Regular"
                requiredStore = 2
            elif(quantityInStore["Stick"]==2):
                print("Not enough chocolate sticks for big size.")
                continue
            else:
                cupSize = "Big"
                requiredStore = 3
            break
        else:
            print("Please enter the correct choice.")
    
    while True: #Loop until 0, 1, or 2 is selected
        print("Choice of flavor: ","1. Vanilla","2. Chocolate",sep="\n")
        flavorChoice=input("Enter your choice (0 to cancel): ")
        if (flavorChoice=="0"):
            print("Order cancelled.")
            return 0 #Exit the function
        elif (flavorChoice=="1" or flavorChoice=="2"):
            flavor="Vanilla" if flavorChoice=="1" else "Chocolate"
            if (flavor=="Vanilla" and quantityInStore["Vanilla"] >= requiredStore*100): break # Check quantity in store
            elif (flavor == "Chocolate" and quantityInStore["Chocolate"] >= requiredStore*100): break # Check quantity in store
            else: print("Not enough",flavor,"ice cream.")
        else:
            print("Please enter the correct choice.")

    while True: #Loop until 0, 1, 2, or 3 is selected 
        print("Choice of topping: ","1. Strawberry","2. Oreo cookies","3. Jelly",sep="\n")
        toppingChoice=input("Enter your choice (0 to cancel): ")
        if (toppingChoice=="0"):
            print("Order is cancelled.")
            return 0 #Exit the function
        elif (toppingChoice=="1" or toppingChoice=="2" or toppingChoice=="3"):
            if toppingChoice=="1":
                topping="Strawberry"
                price=6.50 if cupSize=="Regular" else 8.90
            elif toppingChoice=="2":
                topping="Oreo cookies"
                price=6.20 if cupSize=="Regular" else 8.20
            else:
                topping="Jelly"
                price=5.80 if cupSize=="Regular" else 7.50
            if (topping=="Strawberry" and quantityInStore["Strawberry"] >= requiredStore): break # Check quantity in store
            elif (topping == "Oreo cookies" and quantityInStore["Oreo"] >= requiredStore): break # Check quantity in store
            elif (topping == "Jelly" and quantityInStore["Jelly"] >= requiredStore*10): break # Check quantity in store
            else: print("Not enough",topping,".",end="")
        else:
            print("Please enter the correct choice.")

    while True: #Loop until number is entered
        maxQuantity=[]
        quantity=input("Enter the quantity (0 to cancel): ")
        if (checkInput(quantity)==True):
            if(quantity=="0"):
                print("Order is cancelled.")
                return 0
            quantity=int(quantity)
            notEnough = False
            if (quantityInStore["Stick"] < requiredStore*quantity):
                maxQuantity.append(["Chocolate stick",int(quantityInStore["Stick"]/requiredStore)])
                notEnough = True
            if (flavor=="Vanilla" and quantityInStore["Vanilla"] < requiredStore*quantity*100):
                maxQuantity.append(["Vanilla",int(quantityInStore["Vanilla"]/requiredStore/100)])
                notEnough = True
            if (flavor=="Chocolate" and quantityInStore["Chocolate"] < requiredStore*quantity*100):
                maxQuantity.append(["Chocolate",int(quantityInStore["Chocolate"]/requiredStore/100)])
                notEnough = True
            if (topping=="Strawberry" and quantityInStore["Strawberry"] < requiredStore*quantity):
                maxQuantity.append(["Strawberry",int(quantityInStore["Strawberry"]/requiredStore)])
                notEnough = True
            if (topping=="Oreo cookies" and quantityInStore["Oreo"] < requiredStore*quantity):
                maxQuantity.append(["Oreo cookies",int(quantityInStore["Oreo"]/requiredStore)])
                notEnough = True
            if (topping=="Jelly" and quantityInStore["Jelly"] < requiredStore*quantity*10):
                maxQuantity.append(["Jelly",int(quantityInStore["Jelly"]/requiredStore/10)])
                notEnough = True
            if (notEnough==False): # If enough, then break
                break
            else: # If not enough, show which item not enough and show the maximum quantity can order.  
                lowestQuantity=maxQuantity[0][1] 
                lowestIndex=0 
                for i in range(len(maxQuantity)):
                    if maxQuantity[i][1]<lowestQuantity:
                        lowestQuantity=maxQuantity[i][1]
                        lowestIndex=i
                print("There is not enough",maxQuantity[lowestIndex][0],"in store, maximum quantity is",maxQuantity[lowestIndex][1])
        else:
            continue
        
    price=price*int(quantity) #Total price
    if (flavor=="Vanilla"): quantityInStore["Vanilla"]-=requiredStore*quantity*100
    if (flavor=="Chocolate"): quantityInStore["Chocolate"]-=requiredStore*quantity*100
    if (topping=="Strawberry"): quantityInStore["Strawberry"]-=requiredStore*quantity
    if (topping=="Oreo cookies"): quantityInStore["Oreo"]-=requiredStore*quantity
    if (topping=="Jelly"): quantityInStore["Jelly"]-=requiredStore*quantity*10
    quantityInStore["Stick"]-=requiredStore*quantity
    return [cupSize, flavor, topping, quantity, price]

def salesFunction():
    salesTotalPrice=0.00
    print("Sales:")
    print("-"*75)
    print("{:15s}{:15s}{:15s}{:>15s}{:>15s}".format("items","Size","Topping","Quantity sold","Subtotal"))
    print("-"*75)
    for salesFlavor in ["Vanilla","Chocolate"]:
        count=0 
        for salesSize in ["Regular","Big"]:
            countTopping=0
            if count==0: #Print flavor in front at first time
                count+=1
                print("{:15s}{:15s}".format(salesFlavor,salesSize),end="")
            else: #print blank space (no printing flavor)
                print("{:15s}{:15s}".format("",salesSize),end="")
            for salesTopping in ["Strawberry","Oreo cookies","Jelly"]:
                if countTopping==0: #Print size in front at first time
                    countTopping+=1
                    print("{:15s}".format(salesTopping),end="")
                else: #print blank space (no printing size)
                    print("{:15s}{:15s}{:15s}".format("","",salesTopping),end="")
                itemTotalQuantity=0
                itemTotalPrice=0
                for i in range(len(orderList)): #Print quantity and price
                    if orderList[i][0]==salesSize and orderList[i][1]==salesFlavor and orderList[i][2]==salesTopping:
                        itemTotalQuantity += orderList[i][3] #Sum of repeated ice cream quantity
                        itemTotalPrice += orderList[i][4] #Sum of repeated ice cream price
                        salesTotalPrice += orderList[i][4] #All ice cream total price
                print("{:>15d}{:>15.2f}".format(itemTotalQuantity,itemTotalPrice))
    print("-"*75)
    print("{}{}{}{:.2f}".format("Total", " "*(75-len("Total RM")-len(str(salesTotalPrice))),"RM",salesTotalPrice))
    print("="*75)

def stockFunction():
    print("\nIngredients left:","-"*38,sep="\n")
    print("{:<20s}{:>10d}{:>8s}".format("Chocolate ice-cream",quantityInStore["Chocolate"],"gram"))
    print("{:<20s}{:>10d}{:>8s}".format("Vanilla ice-cream",quantityInStore["Vanilla"],"gram"))
    print("{:<20s}{:>10d}{:>8s}".format("Strawberry",quantityInStore["Strawberry"],"pieces"))
    print("{:<20s}{:>10d}{:>8s}".format("Oreo cookies",quantityInStore["Oreo"],"pieces"))
    print("{:<20s}{:>10d}{:>8s}".format("Jelly",quantityInStore["Jelly"],"gram"))
    print("{:<20s}{:>10d}{:>8s}".format("Chocolate stick",quantityInStore["Stick"],"sticks"))
    print("-"*38)

def checkInput(check):
    if (check.isdigit()): # Check int or not
        return True
    else:
        if ("." in check and check.replace(".","").isdigit()): # Check float or not
            print("Cannot accept number with decimals places.")
        elif (check.startswith("-") and check[1:].isdigit()): # Check negative or not
            print("Cannot accept negative number.")
        else:
            print("Cannot accept characters.")

orderList = []
print("===You melt I melt Shop===")
print("\nEnter the quantity for :")

while True: # Loop until input is positive integer for every store item
    chocolate=input("Chocolate ice-cream in kg -> ")
    if (checkInput(chocolate)==True):
        if (chocolate=="0"):
            print("Cannot accept 0.")
            continue
        chocolate=int(chocolate)*1000
        break
while True:
    vanilla=input("Vanilla ice-cream in kg -> ")
    if (checkInput(vanilla)==True):
        if (vanilla=="0"):
            print("Cannot accept 0.")
            continue
        vanilla=int(vanilla)*1000
        break
while True:
    strawberry=input("Boxes of Strawberry -> ")
    if (checkInput(strawberry)==True):
        if (strawberry=="0"):
            print("Cannot accept 0.")
            continue
        strawberry=int(strawberry)*12
        break
while True:
    oreo=input("Packs of Oreo cookies -> ")
    if (checkInput(oreo)==True):
        if (oreo=="0"):
            print("Cannot accept 0.")
            continue
        oreo=int(oreo)*14
        break
while True:
    jelly=input("Containers of jelly -> ")
    if (checkInput(jelly)==True):
        if (jelly=="0"):
            print("Cannot accept 0.")
            continue
        jelly=int(jelly)*2000
        break
while True:
    stick=input("Packs of chocolate stick -> ")
    if (checkInput(stick)==True):
        if (stick=="0"):
            print("Cannot accept 0.")
            continue
        stick=int(stick)*10
        break
quantityInStore={"Chocolate":chocolate,"Vanilla":vanilla,"Strawberry":strawberry,"Oreo":oreo,"Jelly":jelly,"Stick":stick}
# Tuple is used so another function can change the value
selection = "1"
while (selection!="4"):
    print("\nMenu:","1. Order","2. Check sales","3. Check Stock","4. End the day",sep="\n")
    selection=input("Enter selection (1-4): ")

    if (selection=="1"):
        if (quantityInStore["Chocolate"] < 200 and quantityInStore["Vanilla"] < 200):
            print("Not enough ice creams.")
            continue
        if (quantityInStore["Strawberry"] < 2 and quantityInStore["Oreo"] < 2 and quantityInStore["Jelly"] < 20):
            print("Not enough toppings.")
            continue
        if (quantityInStore["Stick"] < 2):
            print("Not enough chocolate sticks.")
            continue
        counter=0
        while True:
            orderReturn = orderFunction(quantityInStore) #Store return value from order function
            if orderReturn == 0: #Don't store the value
                break
            else:
                orderList.append(orderReturn) #Store the value
                counter+=1

            continueSelection=input("Continue another order? Enter 0 to checkout: ")
            if continueSelection=="0":
                break
        total=0
        listLength=len(orderList)
        for i in range(counter):
            total+=orderList[listLength-counter+i][4]
        if (counter!=0): # If cancel order, it will not print the price
            print("{}{:.2f}".format("The total is RM",total))

    elif (selection=="2"):
        salesFunction()

    elif (selection=="3"):
        stockFunction()

    elif (selection=="4"):
        print("Thank you for using the system.")
    else:
        print("\nIncorrect input. Please try again.")