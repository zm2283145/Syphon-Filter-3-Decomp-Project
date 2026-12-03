#include <stddef.h>
#include <stdint.h>

/* Authored 32-byte matrix prefix view (rotation 3x3 halves, translation). */
typedef struct SfMatrix32 {
    uint16_t rotation[9];
    uint16_t padding_12;
    uint32_t translation[3];
} SfMatrix32;

typedef uint32_t SfAddress;

extern SfMatrix32 gEGSIdentityMatrix;
int32_t TransposeMatrix(SfMatrix32 *input, SfMatrix32 *output);
int32_t MulMatrix0(SfMatrix32 *left, SfMatrix32 *right, SfMatrix32 *output);
int32_t EGSMath_MatrixInvert(const SfMatrix32 *input, SfMatrix32 *output);
int32_t CompMatrixLV(SfMatrix32 *left, const SfMatrix32 *right, SfMatrix32 *output);

int32_t EGSFrameGetRotationMatrix(SfMatrix32 *frame,SfMatrix32 *relative,SfMatrix32 *output)
{
    if (relative == frame) {
        (output)->rotation[0] = (&gEGSIdentityMatrix)->rotation[0];
        (output)->rotation[1] = (&gEGSIdentityMatrix)->rotation[1];
        (output)->rotation[2] = (&gEGSIdentityMatrix)->rotation[2];
        (output)->rotation[3] = (&gEGSIdentityMatrix)->rotation[3];
        (output)->rotation[4] = (&gEGSIdentityMatrix)->rotation[4];
        (output)->rotation[5] = (&gEGSIdentityMatrix)->rotation[5];
        (output)->rotation[6] = (&gEGSIdentityMatrix)->rotation[6];
        (output)->rotation[7] = (&gEGSIdentityMatrix)->rotation[7];
        (output)->rotation[8] = (&gEGSIdentityMatrix)->rotation[8];
    } else if (relative == NULL) {
        (output)->rotation[0] = (frame)->rotation[0];
        (output)->rotation[1] = (frame)->rotation[1];
        (output)->rotation[2] = (frame)->rotation[2];
        (output)->rotation[3] = (frame)->rotation[3];
        (output)->rotation[4] = (frame)->rotation[4];
        (output)->rotation[5] = (frame)->rotation[5];
        (output)->rotation[6] = (frame)->rotation[6];
        (output)->rotation[7] = (frame)->rotation[7];
        (output)->rotation[8] = (frame)->rotation[8];
    } else if (frame == NULL) {
        TransposeMatrix(relative,output);
        (output)->translation[0] = (relative)->translation[0];
        (output)->translation[1] = (relative)->translation[1];
        (output)->translation[2] = (relative)->translation[2];
    } else {
        SfMatrix32 inverse;
        TransposeMatrix(relative,&inverse);
        inverse.translation[0] = (relative)->translation[0];
        inverse.translation[1] = (relative)->translation[1];
        inverse.translation[2] = (relative)->translation[2];
        MulMatrix0(&inverse,frame,output);
    }
    (output)->translation[0] = 0;
    (output)->translation[1] = 0;
    (output)->translation[2] = 0;
    (output)->rotation[1] = (uint16_t)(0u - (output)->rotation[1]);
    (output)->rotation[3] = (uint16_t)(0u - (output)->rotation[3]);
    (output)->rotation[5] = (uint16_t)(0u - (output)->rotation[5]);
    (output)->rotation[7] = (uint16_t)(0u - (output)->rotation[7]);
    (output)->translation[1] = 0u - (output)->translation[1];
    return 0;
}
int32_t EGSFrameGetMatrix(SfAddress frame,SfAddress relative,uint32_t *matrix)
{
    SfMatrix32 *output=(SfMatrix32 *)matrix;
    if(relative==frame){
        *output=gEGSIdentityMatrix;
    }else if(relative==0){
        *output=*(const SfMatrix32 *)((const SfMatrix32 *)(uintptr_t)(frame));
    }else if(frame==0){
        EGSMath_MatrixInvert(((const SfMatrix32 *)(uintptr_t)(relative)),output);
    }else{
        SfMatrix32 inverse;
        EGSMath_MatrixInvert(((const SfMatrix32 *)(uintptr_t)(relative)),&inverse);
        CompMatrixLV(&inverse,((const SfMatrix32 *)(uintptr_t)(frame)),output);
    }
    (output)->rotation[1]=(uint16_t)(0u-(output)->rotation[1]);
    (output)->rotation[3]=(uint16_t)(0u-(output)->rotation[3]);
    (output)->rotation[5]=(uint16_t)(0u-(output)->rotation[5]);
    (output)->rotation[7]=(uint16_t)(0u-(output)->rotation[7]);
    (output)->translation[1]=0u-(output)->translation[1];
    return 0;
}
