class data: #Data object having 3 fields as key, value and chain
    def __init__(self,key,value): #Constructor - __init__ (initialiser)
        # self manjhe 'this'
        self.key = key
        self.value = value
        self.chain = -1
  
class Hashing:
    def __init__(self):
        self.M = int(input("Enter Size of Table = "))
        self._table = [data(-1,-1)]*(self.M) #Array of objects of type data | Underscore indicates that table is private
        #self._privateVarName
        
    def display(self):
        print("INDEX\tKEY\tVALUE\tCHAIN")
        for i in range(self.M):
            print("%d\t %d\t %s\t %d"%(i,self._table[i].key,self._table[i].value,self._table[i].chain))
            
    def insertWO(self, key,val): #Without Replacement
        #Phase 1
        self.index = (key)%(self.M) #Hash Function
        if(self._table[self.index].key == -1): #objOfDataClass.key
            self._table[self.index] = data(key,val) #Placing Object directly
            print("%d inserted at %d"%(key, self.index))
            return
        
        #Phase 2
        else: #Collision Occured, using linear probing for resolving it
            for i in range(1,self.M):
                self.index = (key + i)%(self.M) #Linear Probing | self.index Updates here
                if(self._table[self.index].key == -1):
                    #For Chaining
                    #------------------------------------------------------------------------
                    for j in range(self.M):
                        #(self._table[j].key) % self.M == key % self.M | key refers to newly inserted element
                        #By above condition we're finding elements having same hash values
                        if(((self._table[j].key) % self.M == key % self.M) and (self._table[j].chain == -1)):
                            #(131) % 10 == 61 % 10 ---> 1 == 1 (T) and 2 == -1 (T) ==> T
                            #(21) % 10 == 61 % 10 ---> 1 == 1 (T) and -1 == -1 (T) ==> T
                            self._table[j].chain = self.index #Placing index of newly placed element in recently collided element
                            break
                    #------------------------------------------------------------------------
                    self._table[self.index] = data(key,val)
                    print("%d inserted at index %d"%(key, self.index))
                    return
            else:
                print("Record Insertion Failed")
                
    #Don't do this , as only one is asked
    def insertW(self,key,value):
        self.index = key%self.M
        if(self._table[self.index].key==-1):
            self._table[self.index] = data(key,value)
            return self.index
        
        elif((self._table[self.index].key)%self.M!=self.index):#If non deserving element occupied it
            nonDeservingElement = self._table[self.index]                 #Storing the non deserving key
            self._table[self.index] = data(key,value)                     #Setting the appropriate deserving key
            i = self.index+1                                  #For traversal purpose for finding next empty slot
            chainVal = i                                       #For storing chain
            while(i%self.M != self.index):
                if(self._table[i].key==-1):
                    self._table[i] = nonDeservingElement
                    chainVal = i                   #saving value for chain
                    break
                i = (i+1)%self.M
            for j in range(self.M):         #Setting chain for non deserving key
                if(self.index==self._table[j].chain):
                    print(self._table[j].chain)
                    self._table[j].chain = chainVal
                    break
            return i
        else:
            self.insertWO(key,value)

    def search(self, key):
        self.count = 1      #Number of comparisons
        for i in range(self.M):
            self.index = (key + i)%(self.M)
            #Normal Search as in assignment 1
            if(self._table[self.index].key == key): 
                print("\n%d found at index %d"%(key, self.index))
                print("Value stored at %d = %s"%(key,self._table[self.index].value))
                print("%d comparisons required"%(self.count))
                return self.index
            
            #Searching via Chain values
            elif(self._table[self.index].chain!=-1):
                while(self._table[self.index].chain!=-1):
                    if(self._table[self._table[self.index].chain].key == key):
                        print("With the help of Chaining",self.index)
                        print("\n%d found at index %d"%(key, self.index))
                        print("Value stored at %d = %d"%(key,self._table[self.index].value))
                        print("%d comparisons required"%(self.count))
                        return self._table[self.index].chain
                    
                    self.index = self._table[self.index].chain #Update condition for while
            else:
                self.count += 1
        else:
            print("Sorry, Record not found")
            return -1
            
    def deleteKey(self,key):
        self.index = self.search(key)
        if(self.index!=-1):
            self._table[self.index].key = -1
            self._table[self.index].value = -1
            chainVal = self._table[self.index].chain
            self._table[self.index].chain = -1
            #For chaining
            j = 0
            while(j<self.M):
                #Finding such an element whose chain value matches with the index of element to be deleted.
                if(self._table[j].chain==self.index):
                    self._table[j].chain = chainVal
                    print("DELETED")
                    return
                j+=1
            
h = Hashing()
while(True):
    opt = int(input("\n_-_-_-_-_-_-_-_-_-_-_-_-_ MENU _-_-_-_-_-_-_-_-_-_-_-_-_\n1)Insert a Data(With Replacement).\n2)Display Record.\n3)Search Record.\n4)Delete Key.\n5)EXIT.\n Enter Your Choice = "))
    if(opt==1):
        key = int(input("Enter Key = "))
        #v = input("Enter Value for above key = ")
        h.insertWO(key,0) 
        h.display()
    elif(opt==2):
        h.display()
    elif(opt==3):
        key = int(input("Enter Key = "))
        h.search(key)
    elif(opt==4):
        key = int(input("Enter Key = "))
        h.deleteKey(key)
    elif(opt==5):
        exit
    else:
        print("Invalid Option")