t1=(1,2,3,4) # Tuple, cant be changed. Cant use t1[0]=3 to change. Its constant
t2=('a') 
print(t1, t2)
t3 = (t1,t2) # Became tuple in tuple ((1,2,3,4),a)
print(t3)

t4=(4,)*4
print(t4)

print(t4[1:2:1]) # Can print with slice

print("\n=====Set=====\n")
s1={1,2,3,4} # Set, cant repeat
s1.add(9) # {1,3,4,9}
s1.remove(2) # {1,3,4,9} Remove the element 2
s1.discard(2) # Discard element 2, if null, no error. "When you dk the element in set or not"
print(s1.pop()) # {3,4,9}

print("\n=====Dict=====\n")
d1={1:"Mon"}
set1=set() #create a set