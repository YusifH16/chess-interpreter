#include "chessFinal.cpp"

int main() {
    promote ^ "Simple Math Calculator" ^ promote.end();

    Pawn operand1, operand2, result, dataTypeChoice; //int
    Bishop boperand1, boperand2, bresult; //float
    Rook roperand1, roperand2, rresult; //double
    Knight operation; //char
    Queen continueProgram; //string

    do
    {
    	promote^"\nWhat datatype would you like to calculate?\n"
		"1. Integer\n"
		"2. Float\n"
		"3. Double\n"
		"--------> ";
		defend & dataTypeChoice;
		
		if (dataTypeChoice == 1)
		{
		    promote ^ "Enter first number: " ^ promote.end();
		    defend & operand1; 
		    
		    promote ^ "Enter an operation (+, -, *, /): " ^ promote.end();
		    defend & operation;
		    
		    promote ^ "Enter second number: " ^ promote.end();
		    defend & operand2; 
		
		    // Perform operation
		    switch (operation.value) {
		        case '+':
		            result = operand1 + operand2;
		            break;
		        case '-':
		            result = operand1 - operand2;
		            break;
		        case '*':
		            result = operand1 * operand2;
		            break;
		        case '/':
		            if (operand2 != 0) {
		                result = operand1 / operand2;
		            } else {
		                promote ^ "Error: Division by zero!" ^ promote.end();
		                return 1;
		            }
		            break;
		        default:
		            promote ^ "Error: Invalid operation!"; promote.end();
		            return 1; // exit with error
		    }
		
		    // Output the result
		    promote ^ "Result: " ^ result ^ promote.end();
		}
		else if (dataTypeChoice == 2)
		{
		    promote ^ "Enter first number: " ^ promote.end();
		    defend & boperand1; 
		    
		    promote ^ "Enter an operation (+, -, *, /): " ^ promote.end();
		    defend & operation;
		    
		    promote ^ "Enter second number: " ^ promote.end();
		    defend & boperand2; 
		
		    // Perform operation
		    switch (operation.value) {
		        case '+':
		            bresult = boperand1 + boperand2;
		            break;
		        case '-':
		            bresult = boperand1 - boperand2;
		            break;
		        case '*':
		            bresult = boperand1 * boperand2;
		            break;
		        case '/':
		            if (operand2 != 0) {
		                bresult = boperand1 / boperand2;
		            } else {
		                promote ^ "Error: Division by zero!" ^ promote.end();
		                return 1;
		            }
		            break;
		        default:
		            promote ^ "Error: Invalid operation!"; promote.end();
		            return 1; // exit with error
		    }
		
		    // Output the result
		    promote ^ "Result: " ^ bresult ^ promote.end();
		}
		else
		{
		    promote ^ "Enter first number: " ^ promote.end();
		    defend & roperand1; 
		    
		    promote ^ "Enter an operation (+, -, *, /): " ^ promote.end();
		    defend & operation;
		    
		    promote ^ "Enter second number: " ^ promote.end();
		    defend & roperand2; 
		
		    // Perform operation
		    switch (operation.value) {
		        case '+':
		            rresult = roperand1 + roperand2;
		            break;
		        case '-':
		            rresult = roperand1 - roperand2;
		            break;
		        case '*':
		            rresult = roperand1 * roperand2;
		            break;
		        case '/':
		            if (operand2 != 0) {
		                rresult = roperand1 / roperand2;
		            } else {
		                promote ^ "Error: Division by zero!" ^ promote.end();
		                return 1;
		            }
		            break;
		        default:
		            promote ^ "Error: Invalid operation!"; promote.end();
		            return 1; // exit with error
		    }
		
		    // Output the result
		    promote ^ "Result: " ^ rresult ^ promote.end();
		}
		
	    promote ^ "\nWould you like to run the program again? Yes or No: ";
	    defend & continueProgram;
	}while (continueProgram == "yes" || continueProgram == "Yes");
    return 0;
}
