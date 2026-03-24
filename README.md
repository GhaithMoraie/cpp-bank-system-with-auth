#Bank Management System with Authentication (C++)

A console-based bank management system written in C++.
This project simulates a simple banking system with client management, transactions, user authentication, and permission control.

##Features

_Client Management

_Show all clients

_Add new client

_Update client information

_Delete client

_Find client by account number

###Transactions

_Deposit money

_Withdraw money

_Show total balances

###User Management

-Add new users

_Update users

_Delete users

_Find users

###Authentication & Security

_Login system

_User permissions (Admin / Custom permissions)

_Access control for different operations

###Permissions System

.Each user can have specific permissions such as:

_View clients

_Add clients

_Delete clients

_Transactions

_Manage users

_Admin users have full access.

##Data Storage

.Data is stored in text files:

_Clients.txt

_Users.txt

##Concepts Used

_Structs

_Enums

_Bitwise operations (permissions)

_File handling (fstream)

_Vectors

_Multi-level menu system

_Authentication system

##How to Run

###Compile:
g++ main.cpp -o bank
###Run:
./bank

##Example

-Login with username and password

-Access system based on permissions

-Perform banking operations

##Author

Ghaith Moraie
