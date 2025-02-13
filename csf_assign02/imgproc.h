// Header for image processing API functions (imgproc_mirror_h, etc.)
// as well as any helper functions they rely on.

#ifndef IMGPROC_H
#define IMGPROC_H

#include "image.h" // for struct Image and related functions

// Convert input pixels to grayscale.
// This transformation always succeeds.
//
// Parameters:
//   input_img  - pointer to the input Image
//   output_img - pointer to the output Image (in which the transformed
//                pixels should be stored)
void imgproc_grayscale( struct Image *input_img, struct Image *output_img );

// Render an output image containing 4 replicas of the original image,
// refered to as A, B, C, and D in the following diagram:
//
//   +---+---+
//   | A | B |
//   +---+---+
//   | C | D |
//   +---+---+
//
// The width and height of the output image are (respectively) twice
// the width and height of the input image.
//
// A is an exact copy of the original input image. B has only the
// red color component values of the input image, C has only the
// green color component values, and D has only the blue color component
// values.
//
// Each of the copies (A-D) should use the same alpha values as the
// original image.
//
// This transformation always succeeds.
//
// Parameters:
//   input_img - pointer to the input Image
//   output_img - pointer to the output Image (which will have
//                width and height twice the width/height of the
//                input image)
void imgproc_rgb( struct Image *input_img, struct Image *output_img );

// Render a "faded" version of the input image.
//
// See the assignment description for an explanation of how this transformation
// should work.
//
// This transformation always succeeds.
//
// Parameters:
//   input_img - pointer to the input Image
//   output_img - pointer to the output Image
void imgproc_fade( struct Image *input_img, struct Image *output_img );

// Render a "kaleidoscope" transformation of input_img in output_img.
// The input_img must be square, i.e., the width and height must be
// the same. Assume that the input image is divided into 8 "wedges"
// like this:
//
//    +----+----+
//    |\ A |   /|
//    | \  |  / |
//    |  \ | /  |
//    | B \|/   |
//    +----+----+
//    |   /|\   |
//    |  / | \  |
//    | /  |  \ |
//    |/   |   \|
//    +----+----+
//
// The wedge labeled "A" is the one that will be replicated 8 times
// in the output image. In the output image,
//
//    Wedge A will have exactly the same pixels as wedge A in
//    the input image, in the same positions.
//
//    Wedge B will have exactly the same pixels as wedge A, but the
//    column and row are transposed. (I.e., it is a reflection across
//    the diagonal.)
//
//    All other wedges are mirrored versions of A such that the overall
//    image is symmetrical across all four lines dividing the image
//    (vertical split, horizontal split, and the two diagonal splits.)
//
// Parameters:
//   input_img  - pointer to the input Image
//   output_img - pointer to the output Image (in which the transformed
//                pixels should be stored)
//
// Returns:
//   1 if successful, 0 if the transformation fails because the
//   width and height of input_img are not the same.
int imgproc_kaleidoscope( struct Image *input_img, struct Image *output_img );

// TODO: add prototypes for your helper functions

// Get the RBGA Value of a data point
//
// Parameters:
//   val  - value of data
//   result - pointer/list of RGBA storage
//        red -> index 0
//        green -> index 1
//        blue -> index 2
//        alpha -> index 3
void getRGBA (uint32_t val, uint32_t * result);

// Get the RBGA Int Representation From the RGBA values
//
// Parameters:
//   red  - value of red (0-255)
//   green  - value of blue (0-255)
//   blue  - value of blue (0-255)
//   alpha  - value of alpha (0-255)
// Return:
//   The int representation
uint32_t getIntRepresentationOfRGB (uint32_t red, uint32_t green, uint32_t blue, int alpha);

// Get and reflect slice A across the diagonial to get the top left corner
//
// Parameters:
//   midpoint  - half the length
//   sliceA  -  2D array to the slice A
//   result  - 2D array to store the result
void getTopLeftCorner(int totalLength, int midpoint, uint32_t * data, uint32_t result[midpoint][midpoint]);

// Gets the kaledioscope as a 2D array
//
// Parameters:
//   totalLength - the correct length to account for odd
//   length - just midpoints * 2 as it is the "fake" length
//   midpoint  - half the length
//   data  -  1D array of the input image
//   result  - 2D array to store the result
void getKal2DRep(int totalLength, int length, int midpoint, uint32_t * data, uint32_t result[length][length]);

#endif // IMGPROC_H
