n1=int(input("Enter first integers: "))
n2=int(input("Enter second integers: "))
n3=int(input("Enter third integers: "))

max = n1
min = n1

if max<n2: max=n2
if max<n3: max=n3

if min>n2: min=n2
if min>n3: min=n3

print("The smallest integer is",min,"and the biggest is",max)