// C implementations of image processing functions

#include <stdlib.h>
#include <assert.h>
#include "imgproc.h"

// TODO: define your helper functions here
void getRGBA (uint32_t val, uint32_t * result){
  uint32_t original = val;

  // Gets the alpha value
  result[3] = (val << 24) >> 24;

  // Gets the blue value 
  val = original;
  result[2] = (val << 16) >> 24;

  // Gets the green value 
  val = original;
  result[1] = (val << 8) >> 24;

  // Gets the red value 
  val = original;
  result[0] = (val >> 24);
}

int getIntRepresentationOfRGB (uint32_t red, uint32_t green, uint32_t blue, int alpha){
  int result = 0;

  // Sets the red value
  result |= red;

  // Sets the green value
  result = result << 8;
  result |= green;

  // Sets the blue value
  result = result << 8;
  result |= blue;

  // Sets the alpha value
  result = result << 8;
  result |= alpha;

  return result;
}
// Convert input pixels to grayscale.
// This transformation always succeeds.
//
// Parameters:
//   input_img  - pointer to the input Image
//   output_img - pointer to the output Image (in which the transformed
//                pixels should be stored)
void imgproc_grayscale( struct Image *input_img, struct Image *output_img ) {
  uint32_t RGBAValue[4];
  uint32_t grayValue;
  int totalLength = input_img -> width * input_img -> height;
  for (int i = 0; i < totalLength; i++) {
    getRGBA(input_img -> data[i], RGBAValue);
    grayValue = (79 * RGBAValue[0] + 128 * RGBAValue[1] + 49 * RGBAValue[2])/256;
    output_img -> data[i] = getIntRepresentationOfRGB (grayValue, grayValue, grayValue, RGBAValue[3]);
  }
}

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
void imgproc_rgb( struct Image *input_img, struct Image *output_img ) {
  // TODO: implement
}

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
void imgproc_fade( struct Image *input_img, struct Image *output_img ) {
  // TODO: implement
}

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
int imgproc_kaleidoscope( struct Image *input_img, struct Image *output_img ) {
  // TODO: implement
  return 0;
}
