from Classes import Receipt
from Classes import Food

def mainMenu(): # Done
    menuDict = {
        1:"Add new food",
        2:"Make order",
        3:"Display sales",
        4:"Quit"
    }
    return menuDict

def foodMenu(): #Done
    foodDict = {}
    print("Food Menu:")
    with open("Group Assignment/menu.txt") as menuFile:
        menuNumber=0
        for line in menuFile:
            menuNumber+=1
            line = line.strip()
            splitMenu=line.split("#")
            foodDict[menuNumber] = Food(splitMenu[0],splitMenu[1],splitMenu[2])
    return foodDict

def addNewFood(): # Done
    newFoodList=[]
    newFoodList.append(input("Enter meal name: "))
    newFoodList.append(input("Enter food details: "))
    newFoodList.append(input("Enter food price: "))
    with open("Group Assignment/menu.txt","a") as menuFile:
        menuFile.write("#".join(newFoodList) + "\n") # Append data into menu.txt
    with open("Group Assignment/sales.txt","a") as salesFile:
        salesFile.write("#".join([newFoodList[0],"0","0"])+"\n") # Append data into sales.txt
    print("New meal",newFoodList[0],"added.") # Display added

def makeOrder():
    ordering = Receipt()
    foodMenuDict = foodMenu()
    while (True):
        for key,value in foodMenuDict.items():
            print(key,". ",value,sep="")
        foodSelection=int(input("\nEnter selection: "))
        # Validate input (cannot "0"/out of selection). Remove the "int" 
        foodQuantity=int(input("Quantity: "))
        # Validate input (cannot "0"). Remove the "int"

        ordering.addItem(foodMenuDict[foodSelection],foodQuantity)
        
        anotherItem=input("Continue another item? Enter 0 to quit: ")
        print()
        if (anotherItem=="0"):
            break
    ordering.printReceipt()

    # Store into sales.txt
    with open("Group Assignment/sales.txt","r") as salesFile:
        change=salesFile.readlines()
        for item in ordering.foodItems:
            lineCount = 0 # Count line
            salesFile.seek(0) #Reset file line back to index 0
            for line in salesFile:
                line=str(line).strip()
                line=line.split("#")
                if (str(item[0]).startswith(line[0])):
                    newQuantity = str(int(line[1])+item[1]) # Change quantity
                    newSubtotal = "{:.2f}".format(float(line[2])+item[2]) # Change subtotal
                    change[lineCount]=line[0]+"#"+newQuantity+"#"+newSubtotal+"\n" # Change file line text
                lineCount+=1
    with open("Group Assignment/sales.txt","w") as salesFile:
        salesFile.writelines(change)

def displaySales(): # Done
        sumOfSubtotal=0
        print("-"*60)
        print("{:<30s}{:>10s}{:>20s}".format("Meal","Quantity","Subtotal"))
        print("-"*60)
        with open("Group Assignment/sales.txt") as salesFile:
            for line in salesFile:
                line=line.strip() # Remove "\n" from each line
                splitSales=line.split("#")
                print("{:<30s}{:>10s}{:>20s}".format(splitSales[0],splitSales[1],splitSales[2]))
                sumOfSubtotal += float(splitSales[2])
        print("-"*60)
        sumOfSubtotal = "{:.2f}".format(sumOfSubtotal)
        print("{}{}{}{:0s}".format("Total", " "*(61-len("Total RM")-len(sumOfSubtotal)),"RM",sumOfSubtotal))
        print("="*60)