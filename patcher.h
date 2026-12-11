
// Patch signature and location
struct defpatch {
 const char* sig; // signature
 uint32_t sigsize; // signature length
 int32_t poffset;  // offset from the end of the signature to the patch location
};



//***********************************************************************
//* Find the signature and apply the patch
//***********************************************************************
uint32_t patch(struct defpatch fp, uint8_t* buf, uint32_t fsize, uint32_t ptype);

//****************************************************
//* Patch routines for different chipsets and operations
//****************************************************

uint32_t pv7r22 (uint8_t* buf, uint32_t fsize);
uint32_t pv7r22_2 (uint8_t* buf, uint32_t fsize);
uint32_t pv7r22_3 (uint8_t* buf, uint32_t fsize);
uint32_t pv7r2 (uint8_t* buf, uint32_t fsize);
uint32_t pv7r11 (uint8_t* buf, uint32_t fsize);
uint32_t pv7r1 (uint8_t* buf, uint32_t fsize);
uint32_t perasebad (uint8_t* buf, uint32_t fsize);

