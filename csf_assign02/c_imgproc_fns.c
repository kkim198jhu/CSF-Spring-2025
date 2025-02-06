// C implementations of image processing functions

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include "imgproc.h"


// TODO: define your helper functions here
// Get the RBGA Value of a data point
//
// Parameters:
//   val  - value of data
//   result - pointer/list of RGBA storage
//        red -> index 0
//        green -> index 1
//        blue -> index 2
//        alpha -> index 3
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

// Get the RBGA Int Representation From the RGBA values
//
// Parameters:
//   red  - value of red (0-255)
//   green  - value of blue (0-255)
//   blue  - value of blue (0-255)
//   alpha  - value of alpha (0-255)
// Return:
//   The int representation
uint32_t getIntRepresentationOfRGB (uint32_t red, uint32_t green, uint32_t blue, int alpha){
  uint32_t result = 0;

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

// Get the slice A in a square in that where slice B should be is
// filled in with pixel set to 0
//
// Parameters:
//   data  -  pointer to the data
//   midpoint  - half the length
//   results  - pointer to an int to the result
void getSliceA(uint32_t * data, int midpoint, uint32_t result[midpoint][midpoint]){
  int totalLength = midpoint * 2;
  for (int i = 0; i < midpoint; i ++){
      for (int j = 0; j < i; j ++){
        result[i][j] = 0;
      }
      for (int j = i; j < midpoint; j++){
        result[i][j] = data[i * totalLength + j];
      }
  }
}

// Reflect slice A across the diagonial to get the top left corner
//
// Parameters:
//   midpoint  - half the length
//   sliceA  -  2D array to the slice A
//   result  - 2D array to store the result
void reflectSliceA(int midpoint, uint32_t sliceA[midpoint][midpoint], uint32_t result[midpoint][midpoint]){
  for (int i = 0; i < midpoint; i ++){
      for (int j = 0; j < i; j ++){
        result[i][j] = sliceA[j][i];
      }
      for (int j = i; j < midpoint; j++){
        result[i][j] = sliceA[i][j];
      }
  }
}


// Reflect slice A across the y-axis and the across the x axis
//
// Parameters:
//   midpoint  - half the length
//   topLeft  -  2D array of the topLeft corner
//   result  - 2D array to store the result
void placeSlice(int length, int midpoint, uint32_t topLeft[midpoint][midpoint], uint32_t result[length][length]){
  int topPicture [midpoint][length];

  //Copies it over and reflects it across
  for (int i = 0; i < midpoint; i++){
    for (int j = 0; j < midpoint; j++){
        topPicture[i][j] = topLeft[i][j];
        topPicture[i][length - j - 1] = topLeft[i][j];
    }
  }

  ///Copies it over and reflects it down
  for (int i = 0; i < midpoint; i++){
    for (int j = 0; j < length; j++){
        result[i][j] = topPicture[i][j];
        result[length - i - 1][j] = topPicture[i][j];
    }
  }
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

  // Gets and assign grayscale for all pixels
  for (int i = 0; i < totalLength; i++) {
    // Gets RGBA values and find grayscale of values
    getRGBA(input_img -> data[i], RGBAValue);
    grayValue = (79 * RGBAValue[0] + 128 * RGBAValue[1] + 49 * RGBAValue[2])/256;

    // Assigned the grayscale version of pixels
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
  uint32_t RGBAValue[4];
  int height = input_img -> height;
  int width = input_img -> width;
  int count = 0;

  // Goes through each pixel in input
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      getRGBA(input_img -> data[i*height+j], RGBAValue);
      // Set each quardrant in output, calculates new index
      output_img -> data[count] = getIntRepresentationOfRGB(RGBAValue[0], RGBAValue[1], RGBAValue[2], RGBAValue[3]);
      output_img -> data[count+width] = getIntRepresentationOfRGB(RGBAValue[0], 0, 0, RGBAValue[3]);
      output_img -> data[count+width*height*2] = getIntRepresentationOfRGB(0, RGBAValue[1], 0, RGBAValue[3]);
      output_img -> data[count+width*height*2+width] = getIntRepresentationOfRGB(0, 0, RGBAValue[2], RGBAValue[3]);
      count++;
    }
    count+=width;
  }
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
  uint32_t RGBAValue[4];
  int32_t floorRow, floorCol;
  uint64_t tr, tc;
  uint32_t fadedRed, fadedGreen, fadedBlue;
  float height = input_img -> height;
  float width = input_img -> width;
  int count = 0;

  // Goes through each pixel in input
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      getRGBA(input_img -> data[count], RGBAValue);
      // Calculate gradient for both coordinate
      floorRow = (2000 * (i/height)) - 1000;
      floorCol = (2000 * (j/width)) - 1000;
      tr = 1000000 - (floorRow * floorRow);
      tc = 1000000 - (floorCol * floorCol);
      // Calculate new rgb values
      fadedRed = (tr * tc * RGBAValue[0]) / 1000000000000;
      fadedGreen = (tr * tc * RGBAValue[1]) / 1000000000000;
      fadedBlue = (tr * tc * RGBAValue[2]) / 1000000000000;
      output_img -> data[count++] = getIntRepresentationOfRGB(fadedRed, fadedGreen, fadedBlue, RGBAValue[3]);
    }
  }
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
  //Error Handling
  if (input_img -> width != input_img -> height) {
    return 0;
  }

  //Changes depending if it is odd or even
  int midpoint = input_img -> width/2;
  if (input_img -> width % 2 == 1){
    midpoint = input_img -> width/2 + 1;
  }
  
  //Get it in terms of a two-d array
  uint32_t sliceA[midpoint][midpoint];
  getSliceA(input_img -> data, midpoint, sliceA);
  uint32_t topLeftCorner[midpoint][midpoint];
  reflectSliceA(midpoint, sliceA, topLeftCorner);
  uint32_t tempResult[midpoint * 2][midpoint * 2];
  placeSlice(midpoint * 2, midpoint, topLeftCorner, tempResult);

  //Transcibes it over to the normal data
  int count = 0;
  for (int i = 0; i < input_img -> width; i++){
    for (int j = 0; j < input_img -> width; j++){
      output_img -> data[count++] = tempResult[i][j];
    }
  }
  return 1;
}
