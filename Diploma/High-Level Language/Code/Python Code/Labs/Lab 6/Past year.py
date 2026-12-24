# Jan 2022 - Q3c
def add (*data):
    for i in data:
        if(isinstance(i,str)):
            return "".join(data)
        break
    return sum(data)

print(add(1,2,3))
print(add("q","s"))
