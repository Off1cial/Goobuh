#include <stdio.h>

#include "core/util/commandline.h"

#include "core/util/utlvector.h"

int main(int argc, char *argv[])
{
    for (int i = 0; i < argc; i++){
        printf("%s\n", argv[i]);
    }
    
    CommandLine = new CCommandLine;
    CommandLine->CreateCommandLine( argc, argv );
    
    CUtlVector<int> my_vector( 2 );
    my_vector.AddToHead(3);
    my_vector.AddToTail(2);
    my_vector.AddToHead(2);

    printf("Hello, world!\nHas -hello = %d\n", CommandLine->HasParam("-hello"));
    return 0;
}
