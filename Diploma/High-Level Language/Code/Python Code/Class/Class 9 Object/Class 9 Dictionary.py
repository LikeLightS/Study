dict1 = {1: "Monday",1:"Sunday"} # Sunday
print("Same key:",dict1)
dict1 = {0:"Sun",1:"Mon"}
dict1[2] = "Tue" # Adding a key
dict1[1]="Fri" # Update
print("Adding & Updating:",dict1)
dict2=dict(A=1,B=2,C=3,D=4) # Create dict
print("Dict Creation:",dict2)

print("\n====== ======")
#del dict2[1] delete
#dict2.clear() become empty dict
#del dict2 delete the dict

for key in dict1:
    print("looping:",key)

print("\n======Build in function======")
dictstring = {'Mon':1,'Tue':2,'Wed':3,'Thu':4}
print(len(dict1))
print(max(dict1),min(dict1)) # Max and Min of key
print(max(dictstring,key=len)) # Max length of key

print("\n======fromkeys======")
x=(1,2,3,4)
y="jump"
z=("jump,run,climb,crawl")
d1 = dict.fromkeys(x,y) # {1: 'jump', 2: 'jump', 3: 'jump', 4: 'jump'}
d2 = dict.fromkeys(x,z) # {1: 'jump,run,climb,crawl', 2: 'jump,run,climb,crawl', 3: 'jump,run,climb,crawl', 4: 'jump,run,climb,crawl'}
d3 = dict.fromkeys(x) # {1: None, 2: None, 3: None, 4: None}
dictzip = dict(zip(x,z)) # {1: 'j', 2: 'u', 3: 'm', 4: 'p'}

d1=dict.fromkeys(x,'')
for i in range(1,5):
    d1[1]=z[i-1] # Key = value one by one
# d1 = {1: 'jump', 2: 'run', 3: 'climb', 4: 'crawl'}

print("\n======Dict function???======")
d1={1:'one',2:'two',3:'three',4:'four'}
d2=d1.copy() # id not same. If d2=d1, id same
print(d1.popitem()) # (4, 'four') return last item as tuple
print(d1.pop(1)) # one return value
print(d1.pop(1,"Not found")) # no error, but print not found
