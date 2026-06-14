//
//  box_client.c
//  disLAb3
//
//  Created by David Sovann on 25/8/2025.
//

/* box_client.c - Client program for box calculation RPC */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "box.h"

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <server_host> <length> <width> <height>\n", program_name);
    fprintf(stderr, "Example: %s watto.scem.westernsydney.edu.au 2.5 3.0 4.0\n", program_name);
}

int main(int argc, char *argv[]) {
    CLIENT *clnt;
    dimensions dims;
    box_results *result;
    
    /* Check command line arguments */
    if (argc != 5) {
        print_usage(argv[0]);
        exit(EXIT_FAILURE);
    }
    
    /* Parse dimensions from command line */
    dims.length = atof(argv[2]);
    dims.width = atof(argv[3]);
    dims.height = atof(argv[4]);
    
    /* Validate dimensions */
    if (dims.length <= 0 || dims.width <= 0 || dims.height <= 0) {
        fprintf(stderr, "Error: All dimensions must be positive numbers\n");
        exit(EXIT_FAILURE);
    }
    
    /* Create RPC client handle */
    clnt = clnt_create(argv[1], RPC_BOX, BOXVERSION1, "udp");
    if (clnt == NULL) {
        clnt_pcreateerror(argv[1]);
        exit(EXIT_FAILURE);
    }
    
    printf("Connecting to server: %s\n", argv[1]);
    printf("Calculating for box: %.2f x %.2f x %.2f\n",
           dims.length, dims.width, dims.height);
    
    /* Make the remote procedure call */
    result = box_calc_1(&dims, clnt);
    if (result == NULL) {
        clnt_perror(clnt, argv[1]);
        clnt_destroy(clnt);
        exit(EXIT_FAILURE);
    }
    
    /* Display results */
    printf("\n=== BOX CALCULATION RESULTS ===\n");
    printf("Surface area: %.2f square units\n", result->surface);
    printf("Volume: %.2f cubic units\n", result->volume);
    
    /* Clean up */
    clnt_destroy(clnt);
    
    return 0;
}
