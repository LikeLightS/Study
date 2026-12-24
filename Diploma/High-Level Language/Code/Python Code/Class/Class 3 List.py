price=[12.90,25.3,19.5]
product=["Mouse","Keyboard","Speaker"]
c=0
for i in price:
    print(i,product(c))
    c+=1

for i,j in price,product:
    print(i,j)

for i,j in enumerate(price):
    print(product[i],j)

for i,j in zip(price,product):
    print(i,j)