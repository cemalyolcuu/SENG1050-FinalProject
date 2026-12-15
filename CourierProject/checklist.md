# SENG1050 - Group Final Project Requirements Checklist

## A. Data file and parcel records

- [X] Use one source file named project.c.
- [X] Read parcel data from the file and load it into application memory.
- [X] Each record contains destination country, weight in grams, and valuation.
- [X] Use only country names supplied in countries.txt.
- [X] Include at least 50 different countries.
- [X] Use between 2,000 and 5,000 parcel records.
- [X] Keep each country name at or below 20 characters.
- [X] Keep parcel weights in the stated 100 to 50,000 gram range.
- [X] Keep parcel valuations in the stated $10 to $2,000 range.
- [X] Do not repeat the same weight for the same country (the same weight across different countries is allowed).
- [X] Allocate appropriately sized dynamic memory for each stored destination name.

## B. Hash table and BST

- [X] Use a hash table with exactly 127 buckets.
- [X] Store a pointer to a BST root at each hash table index.
- [X] Use the country name as the hash key.
- [X] Use the required djb2 hash function from the instructor's reference.
- [X] Convert each hash value to a valid bucket index and verify the chosen countries' indices.
- [X] Place each parcel in the BST at its country's hash table bucket.
- [X] Represent one parcel with each BST node.
- [X] Organize BST nodes using parcel weight, not valuation.
- [X] Use BST searching and traversal as needed for the menu operations.
- [X] Avoid unnecessary repeated code, as explicitly required.

## C. User menu 

- [X] Show the specified six-option menu after all file records have loaded.
- [X] Option 1: Enter a country and display every parcel's details.
- [X] Option 2: Enter a country and weight; display parcels weighing more and less than the entered weight.
- [X] Option 3: Enter a country; display total parcel weight and total valuation.
- [X] Option 4: Enter a country; display details of the cheapest and most expensive parcels.
- [X] Option 5: Enter a country; display details of the lightest and heaviest parcels.
- [X] Option 6: Exit the program.

## D. Program constraints and error handling

- [X] Request no extra user input beyond what the assignment requires.
- [X] Display no extra output beyond required results and appropriate error messages.
- [X] Never clear the screen while the program runs.
- [X] Check relevant errors, show an appropriate message, and take appropriate action.
- [X] Handle failure to open/read the data file safely.
- [X] Check dynamic memory allocation and handle failures safely.
- [X] Free all dynamically allocated destination names and BST nodes before exiting.
- [X] Use no global variables and no goto statements.
- [X] Use C strings and C memory management, not C++ strings.

## E. Testing and group collaboration

- [X] Test successful menu operations 1 through 5 with known data.
- [X] Test valid country searches and country names not present in the loaded data.
- [X] Test menu 2 with lower, equal, and higher boundary weights as relevant.
- [X] Verify total weights, total valuations, minimums, and maximums manually against sample records.
- [X] Test empty buckets, single-node trees, and trees with multiple nodes where possible.
- [X] Test invalid menu choices and relevant error paths.
- [X] Verify the program works on Cemal's and Ridwan's computers.
- [X] Both group members can explain hashing, BST insertion, traversal, all menu options, and cleanup.
- [X] Give both members repository access and confirm they can pull and push.
- [X] Both members make a reasonable number of meaningful commits with descriptive messages.

## F. Submission Requirements

- [X] Submit only project.c, couriers.txt and checklist.pdf.
- [X] Hand in the checklist in PDF form as checklist.pdf.
- [X] Only one group member submits to the Project Submission Folder.
- [X] Keep the eConestoga confirmation email until marks are received.
