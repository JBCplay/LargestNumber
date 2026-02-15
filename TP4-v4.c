#include <stdlib.h>
#include <string.h>

// Retorna 1 se 'a' deve vir antes de 'b', 0 caso contrário
int AmaiorB(int a, int b) {
    char sA[12], sB[12]; // Buffers para os números
    char comb1[24], comb2[24]; // Buffers para a concatenação

    // Converte os inteiros para string
    sprintf(sA, "%d", a);
    sprintf(sB, "%d", b);

    // Cria as combinações AB e BA
    strcpy(comb1, sA);
    strcat(comb1, sB);

    strcpy(comb2, sB);
    strcat(comb2, sA);

    // Compara as strings
    if (strcmp(comb1, comb2) > 0) {
        return 1;
    } else {
        return 0;
    };
}

int* mergeSort( int* toSort, int size ){
    int *left, *le, *right, *ri, *r;
    int i, lCon, rCon;

    if( size == 1 )
        return toSort;
    
    left = ( int* )malloc( ( size / 2 ) * sizeof( int ) );
    right = ( int* )malloc( ( size / 2 + size % 2 ) * sizeof( int ) );
    if( left == NULL || right == NULL )//para tudo caso tenha ocorrido erro na alocacao
        exit( 1 );

    for( i = 0; i < size / 2; i++ ){//preenche left
        left[i] = toSort[i];
    };
    for( int j = 0; i < size; i++, j++ ){//preenche left
        right[j] = toSort[i];
    };

    le = left;
    ri = right;

    left = mergeSort( left, size / 2 );
    right = mergeSort( right, size / 2 + size % 2 );

    if( le != left )
        free( le );
    if( ri != right )
        free( ri );

    r = ( int* )malloc( size * sizeof( int ) );
    if( r == NULL )//para tudo caso tenha ocorrido erro na alocacao
        exit( 1 );
    
    //ordenacao
    lCon = 0;
    rCon = 0;
    i = 0;

    while( lCon < size / 2 && rCon < size / 2 + size % 2 ){
        if( AmaiorB( left[lCon], right[rCon] ) ){
            r[i] = left[lCon];
            i++;
            lCon++;
        }else{
            r[i] = right[rCon];
            i++;
            rCon++;
        };
    };

    while( lCon < size / 2 ){
        r[i] = left[lCon];
        i++;
        lCon++;
    };

    while( rCon < size / 2 + size % 2 ){
        r[i] = right[rCon];
        i++;
        rCon++;
    };

    free(left);
    free(right);

    return r;
};

char* largestNumber( int* nums, int numsSize ) {
    int* ord = mergeSort( nums, numsSize ), rCon = 1;
    char *r, strTemp[16], *toCat;
    long totalLength = 0;

    if( ord[0] == 0 ){
        free(ord);
        r = ( char* )malloc( 2 * sizeof( char ) );
        r[0] = '0';
        r[1] = '\0';
        return r;
    };

    //Calcula o tamanho total da string final
    for( int i = 0; i < numsSize; i++ ){
        totalLength += sprintf(strTemp, "%d", ord[i]);
    };

    //Aloca a string final de uma vez só
    r = (char*)malloc( (totalLength + 1) * sizeof(char) );
    if( r == NULL )
        exit(1);

    //Preenche a string usando *toCat
    toCat = r; 
    for( int i = 0; i < numsSize; i++ ){
        toCat += sprintf( toCat, "%d", ord[i] );
    };

    free(ord);

    return r;
}
