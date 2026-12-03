#ifndef CORE_HPP
#define CORE_HPP

#include "ConsoleIO.hpp"
#include "ListOfLists.hpp"
#include "ListOfHashTables.hpp"
#include "TinyImageJM.hpp"
#include "Stack.hpp"
#include "HashTable.hpp"
#include "Timer.hpp"
#include "ListOfHashTables.hpp"

class Core
{
    ConsoleIO* con;
    Timer* timer;
    // Data structures are stored as private attributes of the Core class
    // so they can be accessed by different stages of the program without
    // having to pass them as parameters. They are preserved throughout
    // the execution of the program.
    Stack* DS_A;
    ListOfLists* DS_B;
    ListOfHashTables* DS_C;
    HashTable* DS_D;

    //creation of each data structure, to be used in stage1
    ListOfLists* stage1_create_pixel_list(TinyImageJM* img);
    Stack* stage1_create_stack(ListOfLists* pixel_list);
    ListOfHashTables* stage1_create_list_of_hash_tables(ListOfLists* pixel_list);
    HashTable* stage1_create_hash_table(ListOfLists* pixel_list);

    bool stage1(std::string img_name);
    void stage2(Stack* DS_A, ListOfLists* DS_B, ListOfHashTables* DS_C, HashTable* DS_D);

    void cleanup(Stack* DS_A, ListOfLists* DS_B, ListOfHashTables* DS_C, HashTable* DS_D);
    void cleanup(Stack* DS_A, ListOfLists* DS_B, ListOfHashTables* DS_C, HashTable* DS_D);

public:
    Core();
    ~Core();

    void start();
};

#endif // CORE_HPP
