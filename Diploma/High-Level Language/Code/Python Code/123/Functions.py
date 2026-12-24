from Room import Room
from Bill import Bill

def functionMenu ():
    menu_Dictionary = {
        1:"Add Room",
        2:"Book Room",
        3:"Show Records",
        4:"Quit"
    }
    return menu_Dictionary

def roomOptionMenu():
    room_Dictionary = {}
    print("Room Available:")
    with open("123/Room.txt") as roomFile:
        room_Number=0
        for line in roomFile:
            room_Number+=1
            line = line.strip()
            splitMenu=line.split(",")
            room_Dictionary[room_Number] = Room(splitMenu[0],splitMenu[1],splitMenu[2])
    return room_Dictionary

def addRoom():
    new_Room = []
    new_Room.append(input("Enter room type: "))
    while True:
        try:
            room_pax = int(input("Enter pax: "))
            if room_pax <= 0:
                print("Please enter a positive number.\n")
            else:
                new_Room.append(str(room_pax))
                break
        except ValueError:
            print("Invalid input. Please enter a valid number.\n")
    
    while True:
        try:
            room_price = float(input("Enter room price: "))
            if room_price <= 0:
                print("Please enter a positive price.\n")
            else:
                new_Room.append("{:.2f}".format(room_price))
                break
        except ValueError:
            print("Invalid input. Please enter a valid price.\n")

    with open("123/Room.txt", "a") as roomFile:
        roomFile.write(",".join(new_Room) + "\n")
    print("New room", new_Room[0], "added.\n")

def bookRoom():
    bill = Bill()
    room_Option_Menu = roomOptionMenu()
    while True:
        for key,value in room_Option_Menu.items():
            print(key, ". ",value, sep="")
        while True:
            try:
                room_Choice = int(input("\nEnter selection: "))
                if (room_Choice not in room_Option_Menu.keys()):
                    print("Invalid selection. Please try again.")
                else:
                    break
            except ValueError:
                print("Invalid selection. Please try again.")
        while True:
            try:
                room_Quantity = int(input("Number of Room: "))
                if room_Quantity <= 0:
                    print("Please enter positive number.\n")
                else:
                    break
            except ValueError:
                print("Invalid input. Please try again.\n")
        while True:
            try:
                num_Night = int(input("Number of Night: "))
                if num_Night <= 0:
                    print("Please enter positive number.\n")
                else:
                    break
            except ValueError:
                print("Invalid input. Please try again.\n")

        bill.addRoom(room_Option_Menu[room_Choice],room_Quantity,num_Night)

        more_Room = input("Book another room? y/n: ")
        print()
        if more_Room == "n" or more_Room == "N":
            break

    bill.printInvoice()
    store_List = [bill.id,bill.date,bill.totalCharge()]
    with open("123/Bill.txt","a") as billFile:
        billFile.writelines("/".join(store_List)+"\n")

def showRecords():
    with open("123/Bill.txt", "r") as billFile:
        lines = billFile.readlines()  # Read all lines into a list
        
    print("Number of records: ", len(lines))
    print("--------------------------------------------------------")
    print("{:20}{:20}{:>15}".format("Bill No.","Billing Date","Total"))
    print("--------------------------------------------------------")
    
    for line in lines:
        stripLine = line.strip()
        splitLine = stripLine.split("/")
        print("{:20}{:20}{:>15}".format(splitLine[0], splitLine[1], splitLine[2]))
        
    print("========================================================")
