# x = create 
# a = append, continue write the file. (not found == create)
foodmenu=open("File testing/aTextFile.txt","w") # w = overwrite WHOLE file (not found == create)
foodmenu.write("The inside of the file. Using write\n")
foodmenu.write("Does it overwrite ALL content?")
foodmenu=open("File testing/aTextFile.txt","r") # r = read (not found == error)
print(foodmenu.read())
foodmenu.close()

#import os
#os.remove("aTextFile.txt") Delete files

with open("File testing/aTextFile.txt") as foodmenu: #with will close after exiting the block
    print(foodmenu.read(2)) #Print number of words
    print(foodmenu.read(10)) #Continue where previous left of
    print(foodmenu.readline()) #Read whole line. Store in list
    print(foodmenu.readline().strip()) # Strip away "\n" 

print("\n=================================\n")

with open("File testing/aTextFile.txt") as foodmenu:
    print(foodmenu.readline(1)) #Only return 1 line. Eventho 100 is more than the first line.

with open("File testing/aTextFile.txt") as foodmenu:
    print(foodmenu.readlines(30)) #Print all line the 100 went

print("\n================For loop=================\n")

with open("File testing/aTextFile.txt") as foodmenu:
    for i in foodmenu:
        print (i)
        printing = i.split()
        print("{:10s}{:10s}{:10s}{:10s}{:10s}{:10s}{:10s}".format(printing[0],printing[1],printing[2],printing[3],printing[4],printing[5],printing[6]))
        break

print("\n================Writing=================\n")

with open("File testing/aTextFile.txt","a") as foodmenu:
    lists = ["1","2","3","4","5"]
    foodmenu.write("\nNew Line") 
    foodmenu.writelines(lists) # Print \n at back

opening=open("File testing/aTextFile.txt")
print(opening.read())

print("\n================Print input=================\n")

with open("File testing/aTextFile.txt","a") as foodmenu:
    print("\nChicken",file=foodmenu) # Use print to write into file

opening=open("File testing/aTextFile.txt")
print(opening.read())
opening.close()

print("\n================Copy paste=================\n")

with open("File testing/aTextFile.txt") as foodmenu:
    pasting = open("File testing/secondText.txt","w")
    for i in foodmenu:
        pasting.write(i)

pasting=open("File testing/secondText.txt")
print (pasting.read())