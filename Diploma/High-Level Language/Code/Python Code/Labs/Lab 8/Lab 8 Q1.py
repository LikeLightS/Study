file1=open("product.txt","a")
counter=0
while (True):
    counter+=1
    userInput=input('Enter the information of the product (Enter "exit" to end):')
    if userInput=="exit": break
    elif counter%3==0:
        file1.write(userInput)
        file1.write("\n")
    else:
        file1.write(userInput+",")
file1.close()

file1=open("product.txt")
print("{:10s}{:>10s}{:>20s}".format("Product ID","Price","Quantity in Hand"))
for line in file1:
    line=line.strip()
    line=line.split(",")
    print("{:10s}{:>10s}{:>20s}".format(line[0],line[1],line[2]))

#Pastyear
#Jan 2022 1d
file1=open("Labs/Lab 8/employee.txt")
for line in file1:
    line=line.strip()
    line=line.split(',')
    print("{:12}{:>4s}".format(line[0],line[1]))
file1.close()

#Apr 2022 2b
file1=open("Labs/Lab 8/words.txt")
counter=1
for line in file1:
    line=line.strip()
    line=line.split()
    for i in range(len(line)):
        if len(line[i])==4:
            counter+=1
print(counter)
file1.close()

#Aug 2022 2b
file1=open("Labs/Lab 8/data.txt")
counter=0
for line in file1:
    counter+=1
print("The number of lines in the file is:",counter)
file1.close()