n1=int(input("Enter the first side of triangle: "))
n2=int(input("Enter the second side of triangle: "))
n3=int(input("Enter the third side of triangle: "))

if n1==n2 and n1==n3: print("It is a equilateral triangle.")
elif n1!=n2 and n1!=n3: print("It is a scalene triangle.")
else: print("It is a isosceles triangle.")