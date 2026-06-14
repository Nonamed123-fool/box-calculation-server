//
//  server.c
//  disLAb3
//
//  Created by David Sovann on 25/8/2025.
//

#include "box.h"
#include <stdio.h>

box_results *box_calc_1_svc(dimensions *dims, struct svc_req *rqstp) {
    static box_results result;
    
    printf("Processing: %.2f x %.2f x %.2f\n", dims->length, dims->width, dims->height);
    
    result.surface = 2 * (dims->length*dims->width + dims->length*dims->height + dims->width*dims->height);
    result.volume = dims->length * dims->width * dims->height;
    
    return &result;
}

int main() {
    printf("Box calculation server starting...\n");
    /* The generated box_svc.c contains main() */
    return 0;
}
