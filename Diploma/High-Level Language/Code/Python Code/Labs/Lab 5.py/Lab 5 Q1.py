#Question 1
import random

def diceRoll():
    roll = random.randint(1,6)
    print(roll)
    return roll
numRoll = int(input ("Number of dice: "))
sumOfDie=0
for i in range(numRoll):
    roll = diceRoll()
    sumOfDie += roll
print("Die spun is :",sumOfDie)

#Question 2
def sumN(N):
    sumOfN=0
    for i in range(N):
        sumOfN += i+1
        print (i+1,end="")
        if (i!=N-1):
            print(" + ",end="")
    return sumOfN

N = int(input("Enter a positive integer: "))
sumOfN=sumN(N)
print (" =",sumOfN)

#Question 3
def guessing(randomNumber):
    for i in range(5):
        guesses = int(input("Guess the number generated: "))
        if guesses==randomNumber:
            return True
        print("Wrong guesses. You got",4-i,"tries left.")
    return False
randomNumber = random.randint(1,50)
guessed=guessing(randomNumber)
if guessed:
    print("You guessed correctly!")
else:
    print("You had failled to guess. The number is",randomNumber)