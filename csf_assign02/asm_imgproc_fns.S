/*
 * x86-64 assembly language implementations of functions
 */

	.section .text

/* Offsets of struct Image fields */
#define IMAGE_WIDTH_OFFSET   0
#define IMAGE_HEIGHT_OFFSET  4
#define IMAGE_DATA_OFFSET    8

/*
 * TODO: define your helper functions here.
 * Don't forget to use the .globl directive to make
 * them visible to the test code.
 */

/*
 * Implementations of API functions
 */


/*
* Get the RBGA Value of a data point
*
* Parameters:
*   %ebx  - value of data
*   %rcx - pointer/list of RGBA storage
*/
.globl getRGBA
getRGBA:
	/*Gets red value*/
	movq %rbx, %rax /*Sets a temp value eax to the original value*/
	shr $24, %rax /*Rshifts this by 24 bits*/
	movq %rax, (%rcx) /*Assign it into the array*/
	addq $4, %rcx /*Increment it by 4 bytes to get to rcx[1]*/

	/*Gets green value*/
	movq %rbx, %rax /*Sets a temp value eax to the original value*/
	shl $8, %rax /*Lshifts by 8*/
	shr $24, %rax /*Rshifts this by 24 bits*/
	movq %rax, (%rcx) /*Assign it into the array*/
	addq $4, %rcx /*Increment it by 4 bytes to get to rcx[2]*/

	/*Gets blue value*/
	movq %rbx, %rax /*Sets a temp value eax to the original value*/
	shl $16, %rax /*Lshifts by 8*/
	shr $24, %rax /*Rshifts this by 24 bits*/
	movq %rax, (%rcx) /*Assign it into the array*/
	addq $4, %rcx /*Increment it by 4 bytes to get to rcx[3]*/

	/*Gets alpha value*/
	movq %rbx, %rax /*Sets a temp value eax to the original value*/
	shl $24, %rax /*Lshifts by 8*/
	shr $24, %rax /*Rshifts this by 24 bits*/
	movq %rax, (%rcx) /*Assign it into the array*/

	ret

/*
* Get the RBGA Int Representation From the RGBA values
*
* Parameters:
*   %r8 - value of red (0-255)
*   %r9  - value of blue (0-255)
*   %r10  - value of blue (0-255)
*   %r11  - value of alpha (0-255)
* Return:
*   The int representation (%rsi)
*/
.globl getIntRepresentationOfRGB
getIntRepresentationOfRGB:
	movq %r8, %rsi /*Add the value red into the parameter*/
	shl $8, %rsi /*Left shift 8 bits*/

	orq %r9, %rsi /*Add the value blue into the parameter*/
	shl $8, %rsi /*Left shift 8 bits*/

	orq %r10, %rsi /*Add the value green into the parameter*/
	shl $8, %rsi /*Left shift 8 bits*/

	orq %r11, %rsi /*Add the value alpha into the parameter*/
	ret 

.globl getKal2DRep
getKal2DRep:
	/* TODO: implement */
	ret
/*
 * Render an output image containing 4 copies of the original image,
 * refered to as A, B, C, and D in the following diagram:
 *
 *   +---+---+
 *   | A | B |
 *   +---+---+
 *   | C | D |
 *   +---+---+
 *
 * The width and height of the output image are (respectively) twice
 * the width and height of the input image.
 *
 * A is an exact copy of the original input image. B has only the
 * red color component values of the input image, C has only the
 * green color component values, and D has only the blue color component
 * values.
 *
 * Each of the copies (A-D) should use the same alpha values as the
 * original image.
 *
 * This transformation always succeeds.
 *
 * Parameters:
 *   %rdi - pointer to the input Image
 *   %rsi - pointer to the output Image (which will have
 *          width and height twice the width/height of the
 *          input image)
 */
	.globl imgproc_rgb
imgproc_rgb:
	/* TODO: implement */
	ret

/*
 * void imgproc_grayscale( struct Image *input_img, struct Image *output_img );
 *
 * Transform image by converting each pixel to grayscale.
 * This transformation always succeeds.
 *
 * Parameters:
 *   %rdi - pointer to original struct Image
 *   %rsi - pointer to output struct Image
 */
	.globl imgproc_grayscale
imgproc_grayscale:
	movq IMAGE_WIDTH_OFFSET(%rdi), %r8 /*Sets r8 to be the width*/
	imulq IMAGE_HEIGHT_OFFSET(%rdi), %r8 /*Sets r8 to be the width * height to get the total length*/
	movq IMAGE_DATA_OFFSET(%rdi), %r11 /*use %r11 as pointer to input data*/
	movq IMAGE_DATA_OFFSET(%rsi), %r12 /*use %r11 as pointer to output data*/

	movq $0, %r9 /*Sets r9 to 0 to be the count for the loop*/
	
	subq $16, %rsp /*Make enough rome in the stack for my temp array*/
	movq %rsp, %rcx  /* use %rcx as pointer to temp element */

.LinputLoop: /*Starts the for loop to iterate over each pixel*/
	cmpq %r8, %r9 /*Checks if we have ran through all pixels*/
	jg .LinputLoopDone /*Jumps to the end if we are done*/
	
	movq %r11, %rbx /*Set the value as the first parameter for get RGBA*/
	movq %rsp, %rcx /*Set the value of the second parameter for get RGBA*/
	call getRGBA /*Get the function of RGBA*/

	movq %rsp, %r12 /*Gets the start pointer to the temp array*/
	movq $0, %r10 /*Grayscale value is 0/reset*/

	movq (%r12), %rax /*Add red to the temp value*/
	imulq $79, %rax /*Multiply red by 79*/
	addq %rax, %r10 /*Add it to the grascale value*/
	addq $4, %r12 /*Move pointer over by 1 index*/

	movq (%r12), %rax /*Add blue to the temp value*/
	imulq $128, %rax /*Multiply blue by 128*/
	addq %rax, %r10 /*Add it to the grascale value*/
	addq $4, %r12 /*Move pointer over by 1 index*/

	movq (%r12), %rax /*Add green to the temp value*/
	imulq $49, %rax /*Multiply green by 49*/
	addq %rax, %r10 /*Add it to the grascale value*/
	addq $4, %r12 /*Move pointer over by 1 index*/

	movq %r10, %rax /*Resuse rdx as a parameter for division*/
	shr $8, %rax /*divide by 256*/

	movq %rax, %r8 /*Set the first parameter for getIntRepresentationOfRGB*/
	movq %rax, %r9 /*Set the second parameter for getIntRepresentationOfRGB*/
	movq %rax, %r10 /*Set the third parameter for getIntRepresentationOfRGB*/
	movq (%r12), %r11 /*Set the fourth parameter for getIntRepresentationOfRGB*/
	call getIntRepresentationOfRGB

	movl %esi, (%r12) /*Set output of getIntRepresentationOfRGB to output image data*/

	addq $4, %r12 /*Goes to the next output*/
	addq $4, %r11 /*Goes to the next input*/
	incq %r9 /*Increments r9 for the for loop*/

	jmp .LinputLoop /*Start loop again*/

.LinputLoopDone:
	addq $16, %rsp
	ret

/*
 * Render a "faded" version of the input image.
 *
 * See the assignment description for an explanation of how this transformation
 * should work.
 *
 * This transformation always succeeds.
 *
 * Parameters:
 *   %rdi - pointer to the input Image
 *   %rsi - pointer to the output Image
 */
	.globl imgproc_fade

imgproc_fade:
	ret


/*
 * Render a "kaleidoscope" transformation of input_img in output_img.
 * The input_img must be square, i.e., the width and height must be
 * the same. Assume that the input image is divided into 8 "wedges"
 * like this:
 *
 *    +----+----+
 *    |\ A |   /|
 *    | \  |  / |
 *    |  \ | /  |
 *    | B \|/   |
 *    +----+----+
 *    |   /|\   |
 *    |  / | \  |
 *    | /  |  \ |
 *    |/   |   \|
 *    +----+----+
 *
 * The wedge labeled "A" is the one that will be replicated 8 times
 * in the output image. In the output image,
 *
 *    Wedge A will have exactly the same pixels as wedge A in
 *    the input image, in the same positions.
 *
 *    Wedge B will have exactly the same pixels as wedge A, but the
 *    column and row are transposed. (I.e., it is a reflection across
 *    the diagonal.)
 *
 *    All other wedges are mirrored versions of A such that the overall
 *    image is symmetrical across all four lines dividing the image
 *    (vertical split, horizontal split, and the two diagonal splits.)
 *
 * Parameters:
 *   input_img  - pointer to the input Image
 *   output_img - pointer to the output Image (in which the transformed
 *                pixels should be stored)
 *
 * Returns:
 *   1 if successful, 0 if the transformation fails because the
 *   width and height of input_img are not the same.
 */
	.globl imgproc_kaleidoscope
imgproc_kaleidoscope:
	/* TODO: implement */
	ret

	/* This avoids linker warning about executable stack */
.section .note.GNU-stack,"",@progbits

/*
vim:ft=gas:
*/
