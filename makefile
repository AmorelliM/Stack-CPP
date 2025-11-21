todoList: driver.o 
	g++ driver.o -o driver

driver.o: driver.cpp LinkedStack.h node.h
	g++ -c driver.cpp

clean:
	rm *.o driver
