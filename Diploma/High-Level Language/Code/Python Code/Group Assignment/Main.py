import Function

# Reset sales.txt
with open("Group Assignment/menu.txt","r") as menuFile: 
    with open ("Group Assignment/sales.txt","w") as salesFile:
        for line in menuFile:
            splitLine = line.split("#")
            salesFile.write(splitLine[0]+"#0#0\n")

print("***Uncle Roger Chicken***")
selection = "1"
while (selection != "4"):
    print()
    for key,value in Function.mainMenu().items():
        print(key,". ",value,sep="")
    
    selection = input("Enter selection (1~4):")
    print()
    if (selection == "1"):
        Function.addNewFood()
    elif (selection == "2"):
        Function.makeOrder()
    elif (selection == "3"):
        Function.displaySales()
    elif (selection == "4"):
        print("Thank you for using the system.")
    else:
        print ("Invalid selection. Please try again.")
with open("Group Assignment/sales.txt","w"):
    pass