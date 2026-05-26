#include <iostream>
#include <vector>
#include <string>
#include <type_traits> // Needed for is_class (ostream)
#include <stdexcept>

template<typename T>
class Memory {
public:
    static std::vector<T> memory; 
    static int AllAddresses; 
};

template<typename T>
std::vector<T> Memory<T>::memory;
template<typename T>
int Memory<T>::AllAddresses = 0; 

template<typename T>
class CPU {
public:
    static T registers[2]; 
    static T accumulator;

    static int store(T value) {
        Memory<T>::memory.push_back(value);
        return Memory<T>::AllAddresses++; 
    }

    static void load(int addr, int reg) {
        if (addr >= 0 && addr < Memory<T>::memory.size()) 
			registers[reg] = Memory<T>::memory[addr];
		else 
			throw std::out_of_range("Invalid memory address");
    }
    
    //I made an overwrite function that overwrites the memory value when doing input from istream
    static void overwrite(int addr, T value) {
        if (addr >= 0 && addr < Memory<T>::memory.size()) {
            Memory<T>::memory[addr] = value;  // Overwrite the value in memory (used for cin class MyIstream)
        }
    }

    static T add() {
    	accumulator = registers[0] + registers[1];
        return accumulator;
    }

    static T subtract() {
    	accumulator = registers[0] - registers[1];
        return accumulator;
    }

    static T multiply() {
        accumulator = registers[0] * registers[1];
        return accumulator;
    }

    static T divide() {
    	if (registers[1] == 0)
			throw std::runtime_error("Division by Zero");
		accumulator = registers[0] / registers[1];
		return accumulator;
    }

    static bool isEqual() {
        return registers[0] == registers[1];
    }

    static bool isGreater() {
        return registers[0] > registers[1];
    }

    static bool isLess() {
        return registers[0] < registers[1];
	}
	
	static bool isGreaterEqual(){
		return registers[0] >= registers[1];
	}	
	
	static bool isLessEqual(){
		return registers[0] <= registers[1];
	}
	
	static bool isNOTEqual(){
		return registers[0] != registers[1];
	}
};

// Initialize the CPU registers
template<typename T>
T CPU<T>::registers[2];
template<typename T>
T CPU<T>::accumulator;

class Pawn {
public:
    int value;
    int address;

    // Constructor
    Pawn(int value = 0) : value(value) {
        address = CPU<int>::store(value); // Store the value in memory and get address
    }
    


    // Object to Object Arithmetic Operations
    Pawn operator+(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return Pawn(CPU<int>::add());
    }

    Pawn operator-(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return Pawn(CPU<int>::subtract());
    }

    Pawn operator*(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return Pawn(CPU<int>::multiply());
    }

    Pawn operator/(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return Pawn(CPU<int>::divide());
    }

    // Object to Primitive Arithmetic Operations
    Pawn operator+(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num; 
        return Pawn(CPU<int>::add());
    }

    Pawn operator-(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return Pawn(CPU<int>::subtract());
    }

    Pawn operator*(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return Pawn(CPU<int>::multiply());
    }

    Pawn operator/(int num) {
        if (num == 0)
            throw std::runtime_error("Division by Zero");
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return Pawn(CPU<int>::divide());
    }

    // Object to Object Comparison Operations
    bool operator==(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return CPU<int>::isEqual();
    }

    bool operator>(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return CPU<int>::isGreater();
    }

    bool operator<(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return CPU<int>::isLess();
    }
    
    bool operator>=(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return CPU<int>::isGreaterEqual();
    }

    bool operator<=(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return CPU<int>::isLessEqual();
    }

    bool operator!=(const Pawn& p) {
        CPU<int>::load(address, 0);
        CPU<int>::load(p.address, 1);
        return CPU<int>::isNOTEqual();
    }

    // Object to Primitive Comparison Operations
    bool operator==(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return CPU<int>::isEqual();
    }

    bool operator>(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return CPU<int>::isGreater();
    }

    bool operator<(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return CPU<int>::isLess();
    }
    
     bool operator>=(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return CPU<int>::isGreaterEqual();
    }

    bool operator<=(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return CPU<int>::isLessEqual();
    }

    bool operator!=(int num) {
        CPU<int>::load(address, 0);
        CPU<int>::registers[1] = num;
        return CPU<int>::isNOTEqual();
    }


};


class Bishop {
public:
    float value;
    int address;

    Bishop(float value = 0.0f) : value(value) {
        address = CPU<float>::store(value);
    }

    // Object to Object Arithmetic Operations
    Bishop operator+(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return Bishop(CPU<float>::add());
    }

    Bishop operator-(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return Bishop(CPU<float>::subtract());
    }

    Bishop operator*(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return Bishop(CPU<float>::multiply());
    }

    Bishop operator/(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return Bishop(CPU<float>::divide());
    }

    // Object to Primitive Arithmetic Operations
    Bishop operator+(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num; 
        return Bishop(CPU<float>::add());
    }

    Bishop operator-(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return Bishop(CPU<float>::subtract());
    }

    Bishop operator*(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return Bishop(CPU<float>::multiply());
    }

    Bishop operator/(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return Bishop(CPU<float>::divide());
    }

    // Object to Object Comparison Operations
    bool operator==(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return CPU<float>::isEqual();
    }

    bool operator>(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return CPU<float>::isGreater();
    }

    bool operator<(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return CPU<float>::isLess();
    }
    
    bool operator>=(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return CPU<float>::isGreaterEqual();
    }

    bool operator<=(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return CPU<float>::isLessEqual();
    }

    bool operator!=(const Bishop& b) {
        CPU<float>::load(address, 0);
        CPU<float>::load(b.address, 1);
        return CPU<float>::isNOTEqual();
    }

    // Object to Primitive Comparison Operations
    bool operator==(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return CPU<float>::isEqual();
    }

    bool operator>(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return CPU<float>::isGreater();
    }

    bool operator<(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return CPU<float>::isLess();
    }
	
	bool operator>=(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return CPU<float>::isGreaterEqual();
    }

    bool operator<=(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return CPU<float>::isLessEqual();
    }

    bool operator!=(float num) {
        CPU<float>::load(address, 0);
        CPU<float>::registers[1] = num;
        return CPU<float>::isNOTEqual();
    }
    

};

class Rook {
public:
    double value;
    int address;

    Rook(double value = 0.0) : value(value) {
        address = CPU<double>::store(value);
    }

    // Object to Object Arithmetic Operations
    Rook operator+(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return Rook(CPU<double>::add());
    }

    Rook operator-(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return Rook(CPU<double>::subtract());
    }

    Rook operator*(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return Rook(CPU<double>::multiply());
    }

    Rook operator/(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return Rook(CPU<double>::divide());
    }

    // Object to Primitive Operations
    Rook operator+(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num; 
        return Rook(CPU<double>::add());
    }

    Rook operator-(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return Rook(CPU<double>::subtract());
    }

    Rook operator*(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return Rook(CPU<double>::multiply());
    }

    Rook operator/(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return Rook(CPU<double>::divide());
    }

    // Object to Object Comparison 
    bool operator==(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return CPU<double>::isEqual();
    }

    bool operator>(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return CPU<double>::isGreater();
    }

    bool operator<(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return CPU<double>::isLess();
    }

	bool operator>=(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return CPU<double>::isGreaterEqual();
    }

    bool operator<=(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return CPU<double>::isLessEqual();
    }

    bool operator!=(const Rook& r) {
        CPU<double>::load(address, 0);
        CPU<double>::load(r.address, 1);
        return CPU<double>::isNOTEqual();
    }
    
    // Object to Primitive Comparison 
    bool operator==(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return CPU<double>::isEqual();
    }

    bool operator>(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return CPU<double>::isGreater();
    }

    bool operator<(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return CPU<double>::isLess();
    }
    
    bool operator>=(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return CPU<double>::isGreaterEqual();
    }

    bool operator<=(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return CPU<double>::isLessEqual();
    }

    bool operator!=(double num) {
        CPU<double>::load(address, 0);
        CPU<double>::registers[1] = num;
        return CPU<double>::isNOTEqual();
    }


};

// Knight class for char values
class Knight {
public:
    char value;
    int address;

    Knight(char value = '\0') : value(value) {
        address = CPU<char>::store(value);
    }

    // Object to Object Arithmetic Operations
    Knight operator+(const Knight& k) {
        CPU<char>::load(address, 0);
        CPU<char>::load(k.address, 1);
        return Knight(CPU<char>::add());
    }

    // Object to Primitive Arithmetic Operations
    Knight operator+(char num) {
        CPU<char>::load(address, 0);
        CPU<char>::registers[1] = num; 
        return Knight(CPU<char>::add());
    }

    // Object to Object Comparison Operations
    bool operator==(const Knight& k) {
        CPU<char>::load(address, 0);
        CPU<char>::load(k.address, 1);
        return CPU<char>::isEqual();
    }

    bool operator>(const Knight& k) {
        CPU<char>::load(address, 0);
        CPU<char>::load(k.address, 1);
        return CPU<char>::isGreater();
    }

    bool operator<(const Knight& k) {
        CPU<char>::load(address, 0);
        CPU<char>::load(k.address, 1);
        return CPU<char>::isLess();
    }
    
    bool operator>=(const Knight& k) {
        CPU<char>::load(address, 0);
        CPU<char>::load(k.address, 1);
        return CPU<char>::isGreaterEqual();
    }

    bool operator<=(const Knight& k) {
        CPU<char>::load(address, 0);
        CPU<char>::load(k.address, 1);
        return CPU<char>::isLessEqual();
    }

    bool operator!=(const Knight& k) {
        CPU<char>::load(address, 0);
        CPU<char>::load(k.address, 1);
        return CPU<char>::isNOTEqual();
    }

    // Object to Primitive Comparison Operations
    bool operator==(char num) {
        CPU<char>::load(address, 0);
        CPU<char>::registers[1] = num;
        return CPU<char>::isEqual();
    }

    bool operator>(char num) {
        CPU<char>::load(address, 0);
        CPU<char>::registers[1] = num;
        return CPU<char>::isGreater();
    }

    bool operator<(char num) {
        CPU<char>::load(address, 0);
        CPU<char>::registers[1] = num;
        return CPU<char>::isLess();
    }

	bool operator>=(char num) {
        CPU<char>::load(address, 0);
        CPU<char>::registers[1] = num;
        return CPU<char>::isGreaterEqual();
    }

    bool operator<=(char num) {
        CPU<char>::load(address, 0);
        CPU<char>::registers[1] = num;
        return CPU<char>::isLessEqual();
    }

    bool operator!=(char num) {
        CPU<char>::load(address, 0);
        CPU<char>::registers[1] = num;
        return CPU<char>::isNOTEqual();
    }
    
};


// Queen class for string values
class Queen {
public:
    std::string value;
    int address;

    Queen(const std::string& value = "") : value(value) {
        address = CPU<std::string>::store(value);
    }
	
	Queen& operator=(const std::string& str) {
        value = str;  // Update the value
        address = CPU<std::string>::store(value); // Store it in CPU
        return *this; // Return reference to this object
    }
	
    // Object to Object Arithmetic Operations
    Queen operator+(const Queen& q) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::load(q.address, 1);
        return Queen(CPU<std::string>::add());
    }

    // Object to Primitive Arithmetic Operations
    Queen operator+(const std::string& str) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::registers[1] = str; 
        return Queen(CPU<std::string>::add());
    }

    // Object to Object Comparison Operations
    bool operator==(const Queen& q) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::load(q.address, 1);
        return CPU<std::string>::isEqual();
    }

    bool operator>(const Queen& q) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::load(q.address, 1);
        return CPU<std::string>::isGreater();
    }

    bool operator<(const Queen& q) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::load(q.address, 1);
        return CPU<std::string>::isLess();
    }

	bool operator>=(const Queen& q) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::load(q.address, 1);
        return CPU<std::string>::isGreaterEqual();
    }

    bool operator<=(const Queen& q) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::load(q.address, 1);
        return CPU<std::string>::isLessEqual();
    }

    bool operator!=(const Queen& q) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::load(q.address, 1);
        return CPU<std::string>::isNOTEqual();
    }
    
    // Object to Primitive Comparison Operations
    bool operator==(const std::string& str) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::registers[1] = str;
        return CPU<std::string>::isEqual();
    }

    bool operator>(const std::string& str) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::registers[1] = str;
        return CPU<std::string>::isGreater();
    }

    bool operator<(const std::string& str) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::registers[1] = str;
        return CPU<std::string>::isLess();
    }
    
    bool operator>=(const std::string& str) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::registers[1] = str;
        return CPU<std::string>::isGreaterEqual();
    }

    bool operator<=(const std::string& str) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::registers[1] = str;
        return CPU<std::string>::isLessEqual();
    }

    bool operator!=(const std::string& str) {
        CPU<std::string>::load(address, 0);
        CPU<std::string>::registers[1] = str;
        return CPU<std::string>::isNOTEqual();
    }


};

// Used GPT for ostream
class MyOStream {
public:
    // Overloaded operator^ for MyOStream to prevent recursion
    MyOStream& operator^(const MyOStream&) {
        return *this; // Just return the current object for chaining
    }

    // Overloaded operator^ for class types
    template<typename T>
    typename std::enable_if<std::is_class<T>::value && !std::is_same<T, MyOStream>::value, MyOStream&>::type
    operator^(const T& value) {
        std::cout << value.value; 
        return *this; // Return the current object for chaining
    }

    // Overloaded operator^ for non-class types
    template<typename T>
    typename std::enable_if<!std::is_class<T>::value, MyOStream&>::type
    operator^(const T& value) {
        std::cout << value; // Output the value directly
        return *this; // Return the current object for chaining
    }

    // Custom function to end the line
    MyOStream& end() {
        std::cout << std::endl; // Output a new line
        return *this; // Return the current object for chaining
    }
};
MyOStream promote; 

//Referenced the Ostream and created this mostly without chat
class MyIStream {
public:
    template<typename T>
    typename std::enable_if<std::is_class<T>::value, MyIStream&>::type
    operator&(T& value) {
        std::cin >> value.value;
        using ValueType = decltype(value.value);  // Get the actual type of the value member (used gpt for this)
        CPU<ValueType>::overwrite(value.address, value.value);
        return *this;  
    }

    template<typename T>
    typename std::enable_if<!std::is_class<T>::value, MyIStream&>::type
    operator&(T& value) {
        std::cin >> value; 
        return *this;
    }
};
MyIStream defend;






