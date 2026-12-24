import Functions

print("=== Hotel XXX ===")

while True:
    for key,value in Functions.functionMenu().items():
       print(key,". ",value,sep="")

    main_Menu_Choice = input("Enter selection (1~4):")
    print()
    if (main_Menu_Choice == "1"):
        Functions.addRoom()
    elif (main_Menu_Choice == "2"):
        Functions.bookRoom()
    elif (main_Menu_Choice == "3"):
        Functions.showRecords()
    elif (main_Menu_Choice == "4"):
        print("Thank you for using the system.")
        break
    else:
       print ("Invalid choice. Please try again.")