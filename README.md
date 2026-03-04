# Bamboo Inventory

A bamboo shipment manager that implements a linked list struct to hold shipment data.

## Author Information

Made by Logan Fedoroshyn
Programed with C using VSCode
Based on the project description by Joyeeta Barai for CPSC 355 Assignment 2

## Overview

Shipments are stored as nodes in a linked list
each shipment contains Bamboo type, Amount, Date (YYYY-MM-dD), supplier ID

## Functions
`printMenu()` - prints the basic menu

`printInventory()` - prints every shipment and the shipments data

`isExpired()` - BONUS MARK - Helper that compares a given shipped year, month and day to the current day. sets the Expired Date to the shipped date + 7 days. Converts this expired date to an integer value YYYYMMDD and compares it with the current date in the same form. If the current date is passed the expiry date, it returns 1, otherwise it returns 0. 

`loadFile()` - loads the file by looping through each line and verifying the input matched the correct format. If any input is invalid it skips that line and does not attempt to recieve the shipment of that line. If the date formating is incorrect or does not make sense (ex. 2025-45-32) the shipment is not recieved from that line. CHECKS is a shipment is expired using the `isExpired()` function: if it is, the shipment is not recieved. If a product is 2 days away from expiry, it will give a warning message. IF a line is correct and unexpired, a new node is created and added to the linked list at the end. 

`addShipment()` - manually add a shipment to the linked list based on user input in the console. Verifys user input to prevent errors. The new node is then added to the end of the linked list. Uses the `isExpired()` function to compare the shipments expiry with the current day. if the product is expired, it will NOT be added to the list, and if its close to expire it gives a warning message. 

`removeShipment()` - removes a shipment based on an integer user input that represents a shipments index in the linked list (1 indexed for user simplicity). Then updates the pointers of the linked list to correct for the missing node. 

`searchShipment()` - Allows the user to decide which of the following three functions they want to call to search through the inventory for shipments based on either Bamboo type, supplier ID or a date range

`searchByBambooType()` - searches the inventory for any shipments of bamboo of a particular type. Simple linear search by for loop. 

`searchBySupplierID()`  - searches the inventory for any shipments of bamboo from a particular supplier. Simple linear search by for loop. 

`searchByDateRange()` - Searches the inventory for any shipments between some two dates (YYYY-MM-DD). Converts the dates to an integer YYYYMMDD for easy comparision. Simple linear search by for loop

`sortShipment()` - Allows user to chose which factor they want to sort the list via: Amount, date or Bamboo type.

`sortByAmount()` - uses bubblesort to mutate the linked list to be sorted ascending by amount of bamboo. Smallest shipments -> Largest shipments. 

`sortByDate()` - uses bubblesort to mutate the linked list to sort based on date in ascending order. Oldest -> newest. 

`sortByBambooType()` - uses bubblesort to mutate the linked list to be sorted based on the bamboo type in ascesnding order. Type 0 -> 9. 

`generateReport()` - Creates a report (report.txt) with the stock of each bamboo type, the top 3 most stocked bamboo types, and the percent of bamboo stock from each supplier. Outputs the information to a .txt file. Uses the following helper functions to make the report.

`getQuantityOfBambooType()` - loops throigh the inventory to get the total amount of a specific bamboo type

`getPercentOfBambooFromSupplier()` - finds the percentage of all bamboo types sent from a particular supplier. Gets total stock amount and total amount from supplier and uses it to calculate the percent: `return (supplierAmount * 100) / totalBamboo;`

`main()` - Declares the linked list in the first place, then runs the main menu loop that allows the user to operate the system. Makes calls to other fucntions based on user input 1-7. if Users enter anything other than 1-7, the program exits. 

BONUS MARK EXPLAINATION:
my program checks before adding any shipment to the linked list if it is expired based on local time. If it is 7 days passed its shipped date, then the product is expired and will not be added to the inventory list. This means it will not be included in any sort or search algorithms, totals or reports. Effectively expired products will never be recieved.
