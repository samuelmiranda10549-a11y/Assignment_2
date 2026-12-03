#include "Core.hpp"
#include "TinyImageJM.hpp"
#include "RGBPixelXY.hpp"
#include "Timer.hpp"
#include "Menu.hpp"


/* DS implementation notes:
 * 1: One of the lessons we learned in the first assignment is consistency in data structure usage.
 * especially about whether a data structure should delete its elements, I argue no, since the user of a DS
 * may not want so, this has been the source of several double-frees and use-after-frees problems. So,
 * on destruction, a DS should not free the elements, they should be freed by the DS user to maintain modularity
 * and consistency.
 *
 * 2: The data structure nodes should point directly to their stored elements unless an abstraction layer is needed
 * (e.g. to compare) we believe this decision is allowed since the assignment statement does not specify this
 * and it is mentioned that every decision is reasonable if clearly explained and does not contradict the requirements.
 * We believe having an extra "Elem" class for every element adds complexity and may be confusing (like getElem()->getElem()
 * on list nodes, which is code we had on the first assignment), this does not impact modularity as, the Professor said
 * that if we need to store different types on a DS, we should copy the code and replace the types, which we have to do
 * anyway, intermediate class or not. It does not affect integrity either, as clone() can be called directly by the user,
 * which has the advantage that the user knows whether modifications on the DS data will change the original data (which
 * for most data structures in programming languages, it is the case)
 */

Core::Core()
{
    con = new ConsoleIO();
    timer = new Timer();
}

Core::~Core()
{
    delete con;
    delete timer;
}

ListOfLists* Core::stage1_create_pixel_list(TinyImageJM* img)
{
    ListOfLists* pixel_list = new ListOfLists();

    for (unsigned int row = 0; row < img->getHeight(); row++)
    {
        List* row_list = new List();

        for (unsigned int col = 0; col < img->getWidth(); col++)
        {
            RGBPixelXY* pixel = new RGBPixelXY(col, row);
            pixel->getFromRaw(img->getImagePointertoInternal(),
                    img->getWidth(), img->getHeight(), col, row);

            row_list->insertRear(pixel);
        }

        pixel_list->insertRear(row_list);
    }

    return pixel_list;
}

Stack* Core::stage1_create_stack(ListOfLists* pixel_list)
{
    // DS A
    // The pixel list is already in sequential order
    Stack* s = new Stack();

    for (unsigned int row_num = 0; row_num < pixel_list->length(); row_num++)
    {
        List* row_list = pixel_list->retrieve(row_num);

        for (unsigned int col_num = 0; col_num < row_list->length(); col_num++)
        {
            s->push(row_list->retrieve(col_num));
        }
    }

    return s;
}

HashTable* Core::stage1_create_hash_table(ListOfLists* pixel_list)
{
    HashTable* ht = new HashTable();
    //for to get the list by his index
    for (unsigned int row_num = 0; row_num < pixel_list->length(); row_num++)
    {
        List* row_list = pixel_list->retrieve(row_num);

        for (unsigned int col_num = 0; col_num < row_list->length(); col_num++)
        {
            ht->insert(row_list->retrieve(col_num));
        }
    }

    return ht;
}

ListOfHashTables* Core::stage1_create_list_of_hash_tables(ListOfLists* pixel_list)
{
    ListOfHashTables* list_of_ht = new ListOfHashTables();
    //for to get the list by his index
    for (unsigned int row_num = 0; row_num < pixel_list->length(); row_num++)
    {
        List* row_list = pixel_list->retrieve(row_num);
        HashTable* ht = new HashTable();

        for (unsigned int col_num = 0; col_num < row_list->length(); col_num++)
        {
            ht->insert(row_list->retrieve(col_num));
        }

        list_of_ht->insertRear(ht);
    }

    return list_of_ht;
}

bool Core::stage1(std::string img_name)
{
    TinyImageJM* img = new TinyImageJM(img_name);

    if (img->loadImageFromDisk())
    {
        // Create DS B
        timer->start();

        DS_B = stage1_create_pixel_list(img);

        con->printString("Stage 1: DS B (List of Lists) created in ");
        con->printString(std::to_string(timer->stop()) + " us\n");

        // Create DS A
        timer->start();

        DS_A = stage1_create_stack(DS_B);

        con->printString("Stage 1: DS A (Stack) created in ");
        con->printString(std::to_string(timer->stop()) + " us\n");

        // Create DS C
        timer->start();

        DS_C = stage1_create_list_of_hash_tables(DS_B);

        con->printString("Stage 1: DS C (List of Hash Tables) created in ");
        con->printString(std::to_string(timer->stop()) + " us\n");

        // Create DS D
        timer->start();

        DS_D = stage1_create_hash_table(DS_B);

        con->printString("Stage 1: DS D (Hash Table) created in ");
        con->printString(std::to_string(timer->stop()) + " us\n");

        delete img;
        return true;
    }

    delete img;
    return false;
}

void Core::stage2(Stack* DS_A, ListOfLists* DS_B, List* DS_C, HashTable* DS_D)
{
    Menu* m = new Menu();
    int selection = -1; // Invalid is default (-1)

    while (selection < 0 || selection > 4)
    {
        // Selection is invalid if negative
        // (either not a number, or negative number provided) or not in the menu
        m->showMenu();
        selection = m->getSelection();
    }

    delete m;

    switch (selection)
    {
        case 1: // Search (in all DS)
            //stage2_search_all_ds();
            break;
        case 2: // Search in DS C
            //stage2_search_c();
            break;
        case 3: // Other
            // TODO
            break;
        // Exit does not need a case
    }
}

void Core::cleanup(Stack* DS_A, ListOfLists* DS_B, List* DS_C, HashTable* DS_D)
{
    for (unsigned int row = 0; row < DS_B->length(); row++)
    {
        List* row_list = DS_B->retrieve(row);

        for (unsigned int col = 0; col < row_list->length(); col++)
        {
            delete row_list->retrieve(col); // Delete RGBPixelXY
        }

        delete row_list;
    }

    delete DS_A;
    delete DS_B;
    delete DS_C;
    delete DS_D;
}

void Core::start()
{
    // According to requirements, program will ask again any invalid input
    Stack* DS_A = nullptr;
    ListOfLists* DS_B = nullptr;
    List* DS_C = nullptr;
    HashTable* DS_D = nullptr;

    while (DS_A == nullptr)
    {
        con->printString("Enter image name: ");
        std::string img_name = con->readString();

        DS_A = stage1(img_name, &DS_B, &DS_C, &DS_D);
    }

    stage2(DS_A, DS_B, DS_C, DS_D);

    cleanup(DS_A, DS_B, DS_C, DS_D);
}
