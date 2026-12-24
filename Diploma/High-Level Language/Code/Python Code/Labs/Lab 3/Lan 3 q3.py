numGuest=float(input("Enter the number of guest: "))
numRoom=int(numGuest/6)
if (numGuest%6) != 0: numRoom+=1
print(numRoom,"suite room is needed.")

import math
numGuest=int(input("Enter the number of guest: "))
print(math.ceil(numGuest/6),"suite room is needed.")