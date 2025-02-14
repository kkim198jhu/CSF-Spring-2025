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
*   %rdx  - value of data
*   %rcx - pointer/list of RGBA storage
*/
.globl getRGBA
getRGBA:
	
	movl $0, %eax /*Sets a temp value eax to be 0*/
	movl $0, %rcx /*Set up the temp array to be 0*/

	/*Gets red value*/
	movq %rdx, %eax /*Sets a temp value eax to the original value*/
	shr $24, %eax /*Rshifts this by 24 bits*/
	movq %eax, %rcx /*Assign it into the array*/
	addq $4, rcx /*Increment it by 4 bytes to get to rcx[1]*/

	/*Gets green value*/
	movq %rdx, %eax /*Sets a temp value eax to the original value*/
	shl $8, %eax /*Lshifts by 8*/
	shr $24, %eax /*Rshifts this by 24 bits*/
	movq %eax, %rcx /*Assign it into the array*/
	addq $4, rcx /*Increment it by 4 bytes to get to rcx[2]*/

	/*Gets blue value*/
	movq %rdx, %eax /*Sets a temp value eax to the original value*/
	shl $16, %eax /*Lshifts by 8*/
	shr $24, %eax /*Rshifts this by 24 bits*/
	movq %eax, %rcx /*Assign it into the array*/
	addq $4, rcx /*Increment it by 4 bytes to get to rcx[3]*/

	/*Gets alpha value*/
	movq %rdx, %eax /*Sets a temp value eax to the original value*/
	shl $24, %eax /*Lshifts by 8*/
	shr $24, %eax /*Rshifts this by 24 bits*/
	movq %eax, %rcx /*Assign it into the array*/

/*
* Get the RBGA Int Representation From the RGBA values
*
* Parameters:
*   %r8 - value of red (0-255)
*   %r9  - value of blue (0-255)
*   %r10  - value of blue (0-255)
*   %r11  - value of alpha (0-255)
* Return:
*   The int representation (%r12)
*/
.globl getIntRepresentationOfRGB
getIntRepresentationOfRGB:
	movq %r8, %r12 /*Add the value red into the parameter*/
	shl $8, %r12 /*Left shift 8 bits*/

	mov1(%r12, %r9, 1), %r12 /*Add the value blue into the parameter*/
	shl $8, %r12 /*Left shift 8 bits*/

	mov1(%r12, %r10, 1), %r12 /*Add the value green into the parameter*/
	shl $8, %r12 /*Left shift 8 bits*/

	mov1(%r12, %r11, 1), %r12 /*Add the value alpha into the parameter*/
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
	movq IMAGE_WIDTH_OFFSET(%rdi), %r8d /*Sets r8d to be the width*/
	imulq IMAGE_HEIGHT_OFFSET(%rdi), %r8d /*Sets r8d to be the width * height to get the total length*/
	movq IMAGE_DATA_OFFSET(%rdi), %r11d /*use %r11 as pointer to input data*/
	movq IMAGE_DATA_OFFSET(%rsi), %r12d /*use %r11 as pointer to output data*/

	movq $0, %r9d /*Sets r9d to 0 to be the count for the loop*/
	movq $0, %r10d /*Sets r10d this will be out grayscale value that we get from the helper function*/
	pushq %r10d /*preserve %r10d and align stack*/

	movq %vals, %rcx  /* use %r12 as pointer to temp element */

	.LforLoopLength /*Starts the for loop to iterate over each pixel*/
	cmp1 %r8d, %r9d /*Checks if we have ran through all pixels*/
	jg .LforLoopDone /*Jumps to the end if we are done*/
	
	movq %r11d, %rdx /*Set the value as the first parameter for get RGBA*/
	movq %vals, %rcx /*Set the value of the second parameter for get RGBA*/
	call getRGBA /*Get the function of RGBA*/

	movq $vals, %r12d /*Gets the start pointer to the temp array*/
	mov1 (%r10d, %r12d, 79), %r10d /*Add red to the temp value*/
	addq $4, %r12d /*Move pointer over by 1 index*/
	mov1 (%r10d, %r12d, 128), %r10d /*Add green to the temp value*/
	addq $4, %r12d /*Move pointer over by 1 index*/
	mov1 (%r10d, %r12d, 49), %r10d /*Add blue to the temp value*/
	addq $4, %r12d /*Move pointer over by 1 index*/
	movq %r10d, %rdx /*Resuse rdx as a parameter for division*/
	divq %256 /*Divide rdx by 256 and return it into rdx*/

	movq %rdx, %r8 /*Set the first parameter for getIntRepresentationOfRGB*/
	movq %rdx, %r9 /*Set the second parameter for getIntRepresentationOfRGB*/
	movq %rdx, %r10 /*Set the third parameter for getIntRepresentationOfRGB*/
	movq %rsi, %r11 /*Set the fourth parameter for getIntRepresentationOfRGB*/
	call getIntRepresentationOfRGB

	movq %r12, %r12d /*Set output of getIntRepresentationOfRGB to output image data*/

	addq $4, %r12d /*Goes to the next output*/
	addq $4, %r11d /*Goes to the next input*/
	incq %r9d /*Increments r9 for the for loop*/

	jmp .LforLoopLength /*Start loop again*/

	.LforLoopDone
	popq %rbp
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
	movl IMAGE_HEIGHT_OFFSET(%rdi), %eax /* Get image weight from struct */
	movl IMAGE_WIDTH_OFFSET(%rdi), %ebx /* Get image width from struct */
	
	movl $0, %r10d /* Index for new image */
	movl $0, %ecx /* Outter loop variable */
	
	.LoutterLoop
	cmpq %eax, %ecx /* Check if loop variable is less than width */
	je .LendOutterLoop /* Jump to terminate both loops if equal */
	movl $0, %edx /* Inner loop variable */

	.LinnerLoop
	/* Inside */
	cmpq %ebx, %edx /* Check if loop variable is less than height */
	je .LendInnerLoop /* End current inner loop iteration */
	inc %edx /* Increment inner loop variable */ 
	inc %r10d /* Increment index for new image */
	jmp .LinnerLoop /* Jump to go to next iteration of inner loop */

	.LendInnerLoop
	inc %ecx /* Increment outter loop variable */ 
	addl %ebx, %r10d /* Increase index for new image by width */
	jmp .LoutterLoop /* Jump to go to next iteration of outter loop */

	.LendOutterLoop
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
