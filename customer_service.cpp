
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
#define MAX_SIZE 100

class User {
public:
    string Country;
    string Type;
    string UserName;
    string Email;
    int UserID;

    User(int id = 0, string name = " ", string e = " ", string c = " ", string t = " ")
        : UserID(id), UserName(name), Email(e), Country(c), Type(t) {}
    void print() {
        cout << "UserID: " << UserID << endl;
        cout << "Name: " << UserName << endl;
        cout << "Email: " << Email << endl;
        cout << "Country: " << Country << endl;
        cout << "Type: " << Type << endl;
        cout << "------------------------------------------------" << endl;
    }
    void PRINT() {
        cout << UserID << " ";
    }
};

// Doubly linked list class
template <class T>
class list {
public:  // Make node class public
    class node {
    public:
        T data;
        node* next;
        node* prev;
        node(T d, node* p = nullptr, node* n = nullptr) {
            data = d;
            prev = p;
            next = n;
        }
        bool operator==(const T d) const {
            return data.UserID == d;
        }
    };

    class iterator {
        friend class list;
        node* current;

    public:
        iterator() : current(nullptr) {}
        iterator(node* p) : current(p) {}

        T& operator*() {
            return current->data;
        }

        iterator& operator++() { // Pre-increment
            current = current->next;
            return *this;
        }

        iterator operator++(int n) {  // Post-increment
            iterator old = *this;
            current = current->next;
            return old;
        }

        iterator& operator--() {  // Pre-decrement
            current = current->prev;
            return *this;
        }

        bool operator!=(const iterator& rhs) const {
            return current != rhs.current;
        }

        bool operator==(const iterator& rhs) const {
            return current == rhs.current;
        }

        node* getNode() const { return current; }
    };

private:
    node* head;
    node* tail;
    int count = 0;

public:
    list() {
        head = new node(T());  // Sentinel head
        tail = new node(T());  // Sentinel tail
        head->next = tail;
        tail->prev = head;
    }

    ~list() {
        node* current = head;
        while (current != nullptr) {
            node* next = current->next;
            delete current;
            current = next;
        }
    }
   
    // Insert before the given iterator and return iterator to the new node
    iterator Insert(iterator i, T d) {
        node* p = i.current;
        node* t = new node(d, p->prev, p);
        p->prev->next = t;
        p->prev = t;
        count++;
        return iterator(t);
    }

    // Remove the node at the given iterator
    void remove(iterator i) {
        node* p = i.current;
        p->prev->next = p->next;
        p->next->prev = p->prev;
        delete p;
        p = nullptr;
        count--;
    }

    void del(node* n) {
        iterator it(n);
        
           remove(it);
         
        
    }

    // Insert at the head (front) of the list
    void insertatHead(T d) {
        iterator it(head->next);
        Insert(it, d);
    }

    // Insert at the tail (end) of the list
    void insert(T d) {
        node* p = tail;
        node* t = new node(d, p->prev, p);
        p->prev->next = t;
        p->prev = t;
        ++count;
    }

    // Remove from the head
    void removeatHead() {
        if (!empty())
            remove(iterator(head->next));
    }

    // Remove from the tail
    void removeatTail() {
        if (!empty())
            remove(iterator(tail->prev));
    }

    // Get iterator to the beginning
    iterator begin() const {
        return iterator(head->next);  // Return first element
    }

    // Get iterator to the end (sentinel)
    iterator end() const {
        return iterator(tail);  // Return end
    }

    // Check if the list is empty
    bool empty() const {
        return head->next == tail;
    }

    // Get the count of elements
    int getcount() const {
        return count;
    }
};

class HashTable {
    private:
        int size;
        int* array;
        int currentSize;
       
        User** user;
        int getIndex(int key) {
            return key % size;
        }
    
      /*  void Rehash() {
            if (!rehashFlag) return;
    
            int oldSize = size;
            size *= 2;
            int* oldArr = array;
            array = new int[size];
            currentSize = 0;
    
            for (int i = 0; i < size; i++) {
                array[i] = -1;
            }
    
            for (int i = 0; i < oldSize; i++) {
                if (oldArr[i] != -1) {
                    Insert(oldArr[i]);
                }
            }
    
            delete[] oldArr;
        }*/
    
       
    
    
        int doubleHashing(int hashIndex, int i, int key) {
            int hf2 = 1 + key % (size - 2);
            return (hashIndex + i * hf2) % size;
        }
    
    public:
        HashTable(){
           
            size = 10;
            array = new int[size];
            user = new User * [size];
            for (int i = 0; i < size; i++) {
                array[i] = -1;
                user[i] = nullptr;
            }

        }
        void Insert(const int& key,User* u) {
           /* if ((double)currentSize / size > 0.5) {
                Rehash();
            }*/
    
            int hashIndex = getIndex(key);
    
            for (int i = 0; ; i++) {
                int index;
               
                    index = doubleHashing(hashIndex, i, key);
    
                if (array[index] == -1) {
                    array[index] = key;
                    user[index] = u;
                    currentSize++;
                    break;
                }
            }
        }
    
        void Delete(const int& key) {
            int hashIndex = getIndex(key);
    
            for (int i = 0; ; i++) {
                int index;
             
                    index = doubleHashing(hashIndex, i, key);
    
                if (array[index] == -1) {
                    cout << "Key not found." << endl;
                    return;
                }
                if (array[index] == key) {
                    array[index] = -1;
                    user[index] = nullptr;
                    currentSize--;
                    break;
                }
            }
        }
    
        void Update(const int& key, int newValue,User* u) {
            Delete(key);
            Insert(newValue,u);
        }
    
        User* AccessKey(const int& key) {
            int hashIndex = getIndex(key);
    
            for (int i = 0; ; i++) {
                int index;
               
                    index = doubleHashing(hashIndex, i, key);      
    
                if (array[index] == -1) {
                    cout << "Key not found." << endl;
                    return nullptr;
                }
                if (array[index] == key) {
                    return user[index];
                }
            }
    
            return nullptr;
        }
        ~HashTable() {
            delete[] array;
        }
    
    };


    class HashTable_str {
        class Node {
        public:
            string key;
            User* user;
            Node* next;
            Node(string k,User* u) : key(k), user(u),next(nullptr) {}
        };
        int size;
        Node** TABLE;
        int hashFunction(const std::string& key) {
            int hashCode = 0;
            int power = 1;
            for (int i = 0; i < key.length(); i++) {
                hashCode = (hashCode + key[i] * power) % size;
                power = (power * 33) % size;
            }
            return (hashCode + size) % size;
        }
    public:

        HashTable_str(int s=10) : size(s) {
            if (s == 0) return;
           
            TABLE = new Node * [size];
            for (int i = 0; i < size; i++) {
                TABLE[i] = nullptr;
                
            }
        }
        void Insert(const string& key,User* u) {
            int index = hashFunction(key);
            Node* newNode = new Node(key,u);

            if (TABLE[index] == nullptr) {
                TABLE[index] = newNode;
                //user[index] = u;
            }
            else {
                Node* current = TABLE[index];
                while (current->next != nullptr) {
                    current = current->next;
                }
                current->next = newNode;
            }
        }
        void Delete(const string& key) {
            int index = hashFunction(key);
            Node* curr = TABLE[index];
            Node* prev = nullptr;

            while (curr != nullptr && curr->key != key) {
                prev = curr;
                curr = curr->next;
            }

            if (curr == nullptr) {
                cout << "Key not found." << endl;
                return;
            }

            if (prev == nullptr) {
                TABLE[index] = curr->next;
            }
            else {
                prev->next = curr->next;
            }

            delete curr;
        }
      
       /* void Update(const string& key) {
            int index = hashFunction(key);
            Node* curr = TABLE[index];
            while (curr != nullptr) {
                if (curr->key == key) {
                    curr->value = newValue;
                    return;
                }
                curr = curr->next;
            }

            cout << "Key not found." << endl;
        }*/
        User* Access(const string& key) {
            int index = hashFunction(key);
            Node* curr = TABLE[index];
            while (curr != nullptr) {
                if (curr->key == key) {
                    return curr->user;
                }
                curr = curr->next;
            }
            cout << "Key not found." << endl;
            return nullptr;
        }
    };
    class GroupHASH {
    private:
        int size;
        string* array;
        int currentSize;
        User** user;
        int collisionMode; // 0 for linear probing, 1 for quadratic probing

        int hashFunction(const std::string& key) {
            int hashCode = 0;
            int power = 1;
            for (int i = 0; i < key.length(); i++) {
                hashCode = (hashCode + key[i] * power) % size;
                power = (power * 33) % size;
            }
            return (hashCode + size) % size;
        }

        int linearProbing(int hashIndex, int i) {
            return (hashIndex + i) % size;
        }

        int quadraticProbing(int hashIndex, int i) {
            return (hashIndex + i * i) % size;
        }

        int resolveCollision(int hashIndex, int i) {
            switch (collisionMode) {
            case 0: return linearProbing(hashIndex, i);
            case 1: return quadraticProbing(hashIndex, i);
            default: return -1; // Invalid mode
            }
        }

    public:
        GroupHASH(int mode=0) : collisionMode(mode) {
            size = 10;
            array = new string[size];
            user = new User * [size];
            currentSize = 0;

            for (int i = 0; i < size; i++) {
                array[i] = " "; // Initialize as empty
                user[i] = nullptr;
            }
        }
        void setmode(int n) {
            collisionMode = n;
        }
        void Insert(const string& key, User* u) {
            int hashIndex = hashFunction(key);

            for (int i = 0; ; i++) {
                int index = resolveCollision(hashIndex, i);

                if (array[index] == " ") { // Found an empty slot
                    array[index] = key;
                    user[index] = u;
                    currentSize++;
                    return;
                }
            }
        }
        void PRINT() {
            for (int i = 0; i < size; i++) {
                if (array[i] != " ") {
                    cout << array[i] << " ";
                    user[i]->PRINT();
                    cout << endl;
                }
            }
        }
        void Delete(const string& key) {
            int hashIndex = hashFunction(key);

            for (int i = 0; ; i++) {
                int index = resolveCollision(hashIndex, i);

                if (array[index] == " ") { // Key not found
                    cout << "Key not found." << endl;
                    return;
                }
                if (array[index] == key) {
                    array[index] = -1; // Mark slot as empty
                    user[index] = nullptr;
                    currentSize--;
                    return;
                }
            }
        }

        User* AccessKey(const string& key) {
            int hashIndex = hashFunction(key);

            for (int i = 0; ; i++) {
                int index = resolveCollision(hashIndex, i);

                if (array[index] == " ") { // Key not found
                    cout << "Key not found." << endl;
                    return nullptr;
                }
                if (array[index] == key) {
                    return user[index];
                }
            }
        }
        

        ~GroupHASH() {
            delete[] array;
            delete[] user;
        }
    };

    class Complaints {
        int ID;
        int ComplaintID;
        static int IDCount;
        int Usertype; //5=regular,4= new, 3=
        string text;
    public:
        Complaints(int id = 0, int type = 0, string str = " ") {
            IDCount++;
            ComplaintID = IDCount;
            ID = id;
            Usertype = type;
            text = str;
        }
        // Overload comparison operators for heap priority
        bool operator<(const Complaints& other) const {
            if (Usertype != other.Usertype)
                return Usertype < other.Usertype; // Higher priority for lower UserType
            return ComplaintID < other.ComplaintID; // First-come, first-served
        }

        bool operator>(const Complaints& other) const {
            if (Usertype != other.Usertype)
                return Usertype > other.Usertype;
            return ComplaintID > other.ComplaintID;
        }
        bool operator==(const Complaints& rhs)const {
            return(ComplaintID == rhs.ComplaintID);
        }
        void IncrPriority() {
            while (Usertype != 1)
                Usertype--;
            cout << "Priority increased now Complaint is of UserType: " << Usertype << endl;

        }
        void Print() {
            cout << ComplaintID << " " << ID << " " << text;
        }
        void PRINT() {
            cout << text << ", ";
        }
        int getComplaintID() {
            return ComplaintID;
        }
       
    };
    int Complaints::IDCount = 0;

    class Group_HASH {
    private:
        int size;
        Complaints** array;
        int currentSize;
        User** user;
        int collisionMode; // 0 for linear probing, 1 for quadratic probing

        int hashFunction(int key) {
            return key % size;
        }

        int linearProbing(int hashIndex, int i) {
            return (hashIndex + i) % size;
        }

        int quadraticProbing(int hashIndex, int i) {
            return (hashIndex + i * i) % size;
        }

        int resolveCollision(int hashIndex, int i) {
            switch (collisionMode) {
            case 0: return linearProbing(hashIndex, i);
            case 1: return quadraticProbing(hashIndex, i);
            default: return -1; // Invalid mode
            }
        }

    public:
        Group_HASH(int mode = 0) : collisionMode(mode) {
            size = 10;
            array = new Complaints*[size];;
            user = new User * [size];
            currentSize = 0;

            for (int i = 0; i < size; i++) {
                array[i] = nullptr; // Initialize as empty
                user[i] = nullptr;
            }
        }
        void setmode(int n) {
            collisionMode = n;
        }
        void Insert(Complaints* key, User* u) {
            int hashIndex = hashFunction(key->getComplaintID());

            for (int i = 0; ; i++) {
                int index = resolveCollision(hashIndex, i);

                if (array[index] == nullptr) { // Found an empty slot
                    array[index] = key;
                    user[index] = u;
                    currentSize++;
                    return;
                }
            }
        }
        void PRINT() {
            for (int i = 0; i < size; i++) {
                if (array[i] != nullptr) {
                    array[i]->PRINT();
                    user[i]->PRINT();
                    cout << endl;
                }
            }
        }
        void Delete(Complaints* key) {
            int hashIndex = hashFunction(key->getComplaintID());

            for (int i = 0; ; i++) {
                int index = resolveCollision(hashIndex, i);

                if (array[index] == nullptr) { // Key not found
                    cout << "Key not found." << endl;
                    return;
                }
                if (array[index] == key) {
                    array[index] = nullptr; // Mark slot as empty
                    user[index] = nullptr;
                    currentSize--;
                    return;
                }
            }
        }

        Complaints** AccessKey(User* key) {
           // int hashIndex = hashFunction(key->getComplaintID());

            Complaints** C = new Complaints * [10];
            int j = 0;
            for (int i = 0; i < 10; i++) {
                if (user[i]->UserID == key->UserID) {
                    C[j] = array[i];
                    j++;
                }

            }
            C[j] = nullptr;
            return C;
        }
        Complaints** searchbycountry(const string& key) {
            Complaints** C = new Complaints * [10];
            int j = 0;
            for (int i = 0;i<10 ; i++) {
                if (user[i]->Country == key) {
                    C[j] = array[i];
                    j++;
                }
               
            }
            C[j] = nullptr;
            return C;
        }
        ~Group_HASH() {
            delete[] array;
            delete[] user;
        }
    };

   
template<class T>
class MinHeap {
private:
    T h[MAX_SIZE + 1];
    int heapSize;

public:

    MinHeap() {
        heapSize = 0;
    }
    void insert(T d) {
        if (heapSize >= MAX_SIZE) {
            //cout << "Heap overflow. Cannot insert " << d << "\n";
            return;
        }
        heapSize++;
        h[heapSize] = d;
        int i = heapSize;
        while (i > 1 && h[i / 2] > h[i]) {
            swap(h[i / 2], h[i]);
            i = i / 2;
        }
    }

    bool isEmpty() {
        return  (heapSize == 0);
    }

    void display() const {
        for (int i = 1; i <= heapSize; i++) {
            cout << h[i] << " ";
        }
        cout << endl;
    }

    void heapify(int i) {
        int min = i;
        int left = 2 * i;
        int right = 2 * i + 1;
        if (left <= heapSize && h[left] < h[min]) {
            min = left;
        }
        if (right <= heapSize && h[right] < h[min]) {
            min = right;
        }
        if (min != i) {
            swap(h[i], h[min]);
            heapify(min);
        }
    }
    void increasePriority(T*& ptr) {
        if (!ptr) {
            cout << "Invalid complaint pointer.\n";
            return;
        }
        // Find the index of the complaint in the heap
        int index = -1;
        for (int i = 1; i <= heapSize; ++i) {
            if (h[i] == *ptr) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Complaint not found in the heap.\n";
            return;
        }
        // Decrease the UserType for higher priority
        h[index].IncrPriority();
        // Bubble up to maintain heap order
        while (index > 1 && h[index] < h[index / 2]) {
            swap(h[index], h[index / 2]);
            index /= 2;
        }

    }

    T getmin() {

        return h[1];
    }
    void deleteMin() {
        if (heapSize == 0) {
            cout << "Heap underflow. No elements to extract.\n";
            return;
        }
        T minElement = h[1];
        swap(h[1], h[heapSize]);
        heapSize--;
        heapify(1);
    }
    void deleteAll(T val) {
        int i = -1;

        for (int j = 1; j <= heapSize; j++) {
            if (h[j] == val) {
                i = j;
                break;
            }
        }
        if (i == -1) {
            cout << "Element not found in the heap.\n";
            return;
        }
        h[i] = h[heapSize];
        heapSize--;
        heapify(i);
    }

};


// UserList class to manage Users and AVL indexing
class UserList {
private:
    list<User> userList;
    HashTable Id_Index;
    HashTable_str nameIndex;
    HashTable_str emailIndex;
    GroupHASH ByCountry;
    GroupHASH ByType;
    Group_HASH complain;
    MinHeap<Complaints> HEAP;
    Complaints** Comp;
    int compindex = 0;
   
public:
    // Insert User: Insert into list and AVL tree
    UserList() {
        Comp = new Complaints * [10];

    }
    void insertUser( User& user) {
        if (Id_Index.AccessKey(user.UserID)) {
            cout << "UserID " << user.UserID << " already exists. Insertion failed." << endl;
            return;
        }
        // Find the correct position in the list (sorted by UserID)
        list<User>::iterator it = userList.begin();
        list<User>::iterator end = userList.end();
        while (it != end && it.getNode()->data.UserID < user.UserID)
            ++it;
        // Insert before 'it'
        list<User>::iterator inserted_it = userList.Insert(it, user);
        // Get the node pointer
       // list<User>::node* nodePtr = inserted_it.getNode();
        // Insert into hashmap
        Id_Index.Insert(user.UserID,&user);
        nameIndex.Insert(user.UserName, &user);
        emailIndex.Insert(user.Email, &user);
        cout << "User with ID " << user.UserID << " inserted." << endl;

    }
    // Search User: Given UserID, search using AVL and display user record
    void searchUser(int userID)  {
        User*u = Id_Index.AccessKey(userID);
        if (u) {
            cout << "User found:" << endl;
            u->print();
        }
        else cout << "user not found" << endl;
    }
    void SearchByName(string name) {
        User*u = nameIndex.Access(name);
        if (u) {
           
            cout << "User found:" << endl;
            u->print();
        }
        else {
            cout << "User with user name " << name << " not found." << endl;
        }
    }
    void SearchByEmail(string mail) {
        User* u = emailIndex.Access(mail);
        if (u) {
           
            cout << "User found:" << endl;
            u->print();
        }
        else {
            cout << "User with email " << mail << " not found." << endl;
        }
    }
    // Delete User: Given UserID, delete from AVL and list
    void deleteUserbyID(int userID) {
       User*u = Id_Index.AccessKey(userID);
       if (u) {
           list<User>::node n(*u);
           nameIndex.Delete(u->UserName);
           emailIndex.Delete(u->Email);
           
           // Remove from AVL tree
           Id_Index.Delete(userID);
           //userList.del(&n);
           cout << "User with ID " << userID << " deleted." << endl;
       }
       else {
           cout << "User with name " << userID << " not found." << endl;
       }
        
    }
    void deleteUserbyname(string name) {
        User*u = nameIndex.Access(name);
        if (u) {
            list<User>::node n(*u);
            Id_Index.Delete(u->UserID);
            emailIndex.Delete(u->Email);
           
            nameIndex.Delete(name);
            //userList.del(&n);
            cout << "User with name " << name << " deleted." << endl;
        }
        else {
            cout << "User with name " << name << " not found." << endl;
        }
    }
    void deleteUserbyEmail(string mail) {
       User*u = emailIndex.Access(mail);
        if (u) {
            list<User>::node n(*u);

            Id_Index.Delete(u->UserID);
            emailIndex.Delete(mail);
            nameIndex.Delete(u->UserName);
            //userList.del(&n);
            cout << "User with email " << mail << " deleted." << endl;
        }
        else {
            cout << "User with email " << mail << " not found." << endl;
        }
    }

    // Print all Users
    void printAllUsers() const {
        list<User>::iterator it = userList.begin();
        list<User>::iterator end = userList.end();
        while (it != end) {
            User& user = *it;
            user.print();
            ++it;
        }
    }
    void CreateGroup() {
        list<User>::iterator it = userList.begin();
        list<User>::iterator end = userList.end();
        ByCountry.setmode(0);
        ByType.setmode(1);
        while (it != end) {
            User& user = *it;
            User* uptr = &user;
            ByCountry.Insert(user.Country, uptr);
            ByType.Insert(user.Type, uptr);
            ++it;
        }
    }
    void PrintbyGroup() {
        cout << "\nprinting by country: " << endl;
        ByCountry.PRINT();
        cout << "\nprinting by type: " << endl;
        ByType.PRINT();
    }
    void DeletebyGroup() {
       // g1.deletetree();
       // g2.deletetree();
    }

    void RegisterComplaint(int id, string str) {
        User* u = Id_Index.AccessKey(id);
        if (u) {
            int typ = 0;
            if (u->Type == "Platinum")
                typ = 1;
            else if (u->Type == "Gold")
                typ = 2;
            else if (u->Type == "Silver")
                typ = 3;
            else if (u->Type == "New")
                typ = 4;
            else if (u->Type == "Regular")
                typ = 5;

            Comp[compindex] = new Complaints(id, typ, str);
            HEAP.insert(*Comp[compindex]);
            complain.Insert(Comp[compindex],u);//for grouping
            compindex++;
        }
        else cout << "user does not exist" << endl;
    }
    void ServiceComplaint() {
        cout << "\033[31m" << "Processing highest Priority Complaint" << "\033[0m" << endl;
        HEAP.deleteMin();
        cout << "Processed and deleted" << endl;
    }
    void IncreasePriority() {
        cout << "\033[31m" << "Increase priority of which complaint?" << "\033[m" << endl;
        cout << "Increasing Priority of 3rd Registered Complaint" << endl;
        HEAP.increasePriority(Comp[2]);
    }
   void DisplayGroupedComplaints() {
        cout << "\033[31m" << "Displaying Complaints grouped by user ID" << "\033[m" << endl;
        complain.PRINT();
        cout << endl;
    }
    void SearchComplaintByID(int ID) {
        cout << "\033[31m" << "Displaying Complaints grouped by user ID " << ID << "\033[m" << endl;
        User* u = Id_Index.AccessKey(ID);
        Complaints** c = complain.AccessKey(u);
        int j = 0;
        while (c[j] != nullptr) {
            c[j]->PRINT();
            j++;
        }
        cout << endl;

    }
   void SearchComplaintByCountry(string str) {
        cout << "\033[31m" << "\nDisplaying Complaints grouped by country " << str << "\033[m" << endl;
       // User*u = ByCountry.AccessKey(str);
            Complaints** c=complain.searchbycountry(str);
            int j = 0;
            while (c[j] != nullptr) {
                c[j]->PRINT();
                j++;
            }
        cout << endl;
    }

};



int main() {
    UserList userList;

    // Insert Users
    cout << "\033[31m" << "Inserting Users..." << "\033[0m" << endl;
    User u1(101, "Alice", "alice@example.com", "USA", "Platinum");
    User u2(102, "Bob", "bob@example.com", "Canada", "Regular");
    User u3(103, "Charlie", "charlie@example.com", "UK", "Regular");
    User u4(104, "Diana", "diana@example.com", "Germany", "Gold");
    User u5(105, "Eve", "eve@example.com", "France", "Silver");
    User u6(106, "Ash", "ash@example.com", "UK", "Silver");
    User u7(107, "Levi", "levi@example.com", "France", "Platinum");
    User u8(108, "Eren", "eren@example.com", "USA", "Platinum");
    User u9(109, "Gabe", "gabe@example.com", "Canada", "Regular");
    User u10(1010, "Alex", "alex@example.com", "Canada", "Gold");
   
    userList.insertUser(u1);
    userList.insertUser(u2);
    userList.insertUser(u3);
    userList.insertUser(u4);
    userList.insertUser(u5);
    userList.insertUser(u6);
    userList.insertUser(u7);
    userList.insertUser(u8);
    userList.insertUser(u9);
    userList.insertUser(u10);

    // Print all Users
    cout << "\033[31m" << "\nAll Users after insertion:" << "\033[0m" << endl;
    userList.printAllUsers();

    // Search for a specific User
    cout << "\033[31m" << "\nSearching for UserID 102:" << "\033[0m" << endl;
    userList.searchUser(102);

    // Delete a specific User
    cout << "\033[31m" << "\nDeleting UserID 102:" << "\033[0m" << endl;
    userList.deleteUserbyID(102);

    // Attempt to search for the deleted User
    cout << "\nSearching for UserID 102 after deletion by id:" << endl;
    userList.searchUser(102);

    //// Print all Users after deletion
    //cout << "\nAll Users after deletion of UserID 102:" << endl;
    //userList.printAllUsers();

    // Attempt to insert a duplicate UserID
    cout << "\nAttempting to insert duplicate UserID 101:" << endl;
    User u11(101, "Eve Duplicate", "eve2@example.com", "Australia", "Silver");
    userList.insertUser(u11);

    cout << "\033[31m" << "\nSearching by Username: " << "\033[0m" << endl;
    userList.SearchByName("Eve");
    cout << "\033[31m" << "\nSearching by Email: " << "\033[0m" << endl;
    userList.SearchByEmail("diana@example.com");
    userList.SearchByEmail("diana@examplcom");
    cout << "\033[31m" << "\nDeleting by Username: " << "\033[0m" << endl;
    userList.deleteUserbyname("Diana");
    cout << "\033[31m" << "\nDeleting by Email: " << "\033[0m" << endl;
    userList.deleteUserbyEmail("charlie@example.com");
    cout << "\nSearching by name after deleting by email: " << endl;
    userList.SearchByName("Charlie");
    cout << "__________________________________________________________________" << endl;
    cout << "\033[31m" << "\nCreating groups by type and country....: " << "\033[0m" << endl;

    userList.CreateGroup();
    userList.PrintbyGroup();

    userList.RegisterComplaint(101, "Broken product delievered need refund");
    userList.RegisterComplaint(101, "Poor Signals");
    userList.RegisterComplaint(105, "late Delievery");
    userList.RegisterComplaint(105, "Order Misplaced");
    userList.RegisterComplaint(106, "Internet issues");
    userList.RegisterComplaint(107, "Website Crashed");
    userList.RegisterComplaint(108, "Wrong Delievery");
    userList.RegisterComplaint(109, "Poor Quality");
    userList.ServiceComplaint();
    userList.IncreasePriority();
    userList.DisplayGroupedComplaints();
   // userList.SearchComplaintByID(107);
   //userList.SearchComplaintByCountry("USA");

    return 0;
}


