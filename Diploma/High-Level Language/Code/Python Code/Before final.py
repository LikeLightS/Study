# aDict={}
# aDict["Product 1"]={"Price":14.50,"Stock":20}
# aDict["Product 2"]={"Price":25.90,"Stock":10}
# print (aDict)

# list1=[1,2,3,4]
# list2=map(str,list1) #Convert into other datatype
# print (list2)

# num = 107
# binary=bin(num).replace("0b","")
# print(binary)
# dec=int(binary,2)
# print(dec)

class hand:
    def __init__(self, fingerList):
        self.fingerList=fingerList
class finger:
    def __init__(self,size):
        self.size=size

aFingerList = [finger(6),finger(9),finger(10),finger(10),finger(6)]
rightHand = hand(aFingerList)
print(rightHand.fingerList[0].size)