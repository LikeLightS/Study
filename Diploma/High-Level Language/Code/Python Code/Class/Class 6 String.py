message="I am a person."
print(message[0],message[5],message[-2]) #negative count from last char
print(len(message))
# slicing[Starting index:Ending index:Steps]
print(message[:len(message)//2]) #Slicing, display first half
print("1:",message[2:]) #Start from second
print("2:",message[2::2]) #Skip 1 char
print("3:",message[::-1]) #Reverse steps
print("4:",message[2:10:-1]) #No output, becuz index going up, but steps going down.
print("5:",message[-1:10:-1])

#message.lower()
#message.upper()
#message.capitalize() Capital the first char
#message.title() Capital all starting char

print("\nstrip('i'):",message.strip("i")) #Remove most left and right char, default is white space
#print("lstrip:",message.lstrip()) #Remove most left
#print("rstrip:",message.rstrip()) #Remove most right

print("\ncount('a'):",message.count("a")) # Counting
print(message.count("a",0)) # Start from 0
print(message.count("a",0,9)) # Start from 0 til 8

print()
print(message.find("e")) # Find and print index. Print -1 if not found
print(message.rfind("e")) # Starting from right side

print()
print(message.split(),message.split("a")) # Default whitespace. LIST
print(message.split("a",1)) #Split once
print(message.rsplit("a",1)) #From right split once
msg=message.split("a")
print("/".join(msg))

print()
print(message.partition("p")) #Split without removing, once. TUPLE

print()
print(message.replace("a","e")) #Replace ALL a with e
print(message.replace("a","i",1)) #Replace 1 a with i

print(message.center(50)) #Default whitespace, word on center
print(message.center(50,"*")) #Fill left and right with *
print(message.ljust(50,"*")) #Letter at left, fill right
print(message.rjust(50,"*")) #Letter at right, fill left

