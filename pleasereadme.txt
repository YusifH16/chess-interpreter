Chess Program
Description
This project is a custom implementation of a chess simulation programming language using C++. It defines a set of classes representing different chess pieces, including Pawn, Bishop, Rook, Knight, and Queen. Each class incorporates unique properties and methods to facilitate arithmetic and comparison operations, as well as user interaction through custom input and output mechanisms. Additionally, the project defines custom Ostream and Istream classes. The program allows users to create instances of chess pieces, input their values, perform various arithmetic operations on them, and compare them based on their properties.

Implementation Overview
Class Design
Each chess piece is represented by a class that defines its properties and behavior. The first step in creating this project was to develop the Pawn class. After finalizing the Pawn class, I integrated its member functions with the CPU and Memory classes.

CPU: Implementing the CPU was relatively straightforward, though I faced challenges with the store and load functions. The store function is invoked when an object is created, initialized, or altered, while the load function retrieves values for storage in the registers.

Memory: This class features an address counter and a static vector for storage. After confirming that the functions worked for the Pawn class, I duplicated this class structure to create the Bishop class, modifying all int types to float. The implementation for other datatype classes followed a similar pattern.

Queen and Knight: The Queen and Knight classes (representing strings and characters) include only addition operator overloading, as multiplication, division, or subtraction of strings and characters is not necessary.

Ostream and Istream Classes
Creating the Ostream class was manageable, requiring the inclusion of type_traits to differentiate between class and non-class values. This class also includes functions for line termination and an overloaded ^ operator for output.

The Istream class was simpler to implement due to its similarity to the Ostream class. It uses the same foundational code (with some assistance from external resources). When reading a datatype object, the Istream class invokes a function called overwrite from the CPU. This function overwrites the existing value in memory rather than adding to the vector, maintaining the integrity of the stored values.

New Learnings
Throughout this project, I gained insights into how a CPU operates, specifically regarding registers and accumulators. Additionally, I learned to create custom Ostream and Istream classes. Initially, I found it challenging to grasp the concept of implementing my own Ostream, but the experience proved to be a valuable learning process.

Challenges Faced
One significant challenge was creating the registers; understanding their purpose required some research. Ultimately, I discovered that the concept was simpler than I initially thought, but it required time and effort to clarify.