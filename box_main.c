//
//  box_main.c
//  disLAb3
//
//  Created by David Sovann on 25/8/2025.
//

/* box_main.c
   does calculations about boxes using remote procedure calls
   this is the client code
   compile it with the rpcgen-ed code
   e.g., cc box_main.c box_clnt.c box_xdr.c -o box_client
*/
/* box_main.c - client code */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "box.h"

/* print out the box details */
void print_box(float l, float w, float h, float sa, float v)
{
    printf("A box of dimensions %f x %f x %f\n", l, w, h);
    printf("Has surface area of %f\n", sa);
    printf("And a volume of %f\n", v);
}

int main(int ac, char *av[])
{
    CLIENT *c_handle;
    dimensions dims;
    box_results *res;
    
    /* everything comes off the command line so check it's there */
    if (ac != 5) {
        fprintf(stderr, "Usage: %s remote_host length width height\n", av[0]);
        exit(EXIT_FAILURE);
    }
    
    /* grab the dims and store them in the struct */
    dims.length = atof(av[2]);
    dims.width = atof(av[3]);
    dims.height = atof(av[4]);
    
    /* create a connection handle to make RPC calls */
    /* create a connection handle to make RPC calls - try UDP first */
       printf("Attempting UDP connection...\n");
       c_handle = clnt_create(av[1], RPC_BOX, BOXVERSION1, "udp");
       
       if (c_handle == NULL) {
           printf("UDP connection failed. Trying TCP...\n");
           /* try TCP if UDP fails */
           c_handle = clnt_create(av[1], RPC_BOX, BOXVERSION1, "tcp");
           
           if (c_handle == NULL) {
               fprintf(stderr, "Both UDP and TCP connections failed:\n");
               clnt_pcreateerror(av[1]);
               exit(EXIT_FAILURE);
           } else {
               printf("Connected via TCP successfully!\n");
           }
       } else {
           printf("Connected via UDP successfully!\n");
       }
    
    /* make the RPC call */
    res = box_calc_1(&dims, c_handle);
    if (res == NULL) {
        clnt_perror(c_handle, av[1]);
        exit(EXIT_FAILURE);
    }
    
    /* print out the results */
    print_box(dims.length, dims.width, dims.height, res->surface, res->volume);
    
    /* free up the RPC handle */
    clnt_destroy(c_handle);
    
    return 0;
}
