message="The class is very noisy"
print(message[:6]) #until index5 only
print(message[:6:2]) # index 2 and 4 only
print(message[::-1]) # reverse message
print(message[12:1:-1])
print(message.count('s',10)) # Count all "s" after index 10
print(message.find('s',10)) # Find first "s" after index 10
print(message.rfind('s')) # Find first "s" from right side

print(message.partition('-')) # Became tuple