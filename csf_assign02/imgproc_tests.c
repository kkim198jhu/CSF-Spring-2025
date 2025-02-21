#include <assert.h>
#include <stdlib.h>
#include <stdbool.h>
#include "tctest.h"
#include "imgproc.h"

#define ASSERT_SAME(a, b) assert((a) == (b))

// An expected color identified by a (non-zero) character code.
// Used in the "struct Picture" data type.
struct ExpectedColor {
  char c;
  uint32_t color;
};

// Type representing a "picture" of an expected image.
// Useful for creating a very simple Image to be accessed
// by test functions.
struct Picture {
  struct ExpectedColor colors[40];
  int width, height;
  const char *data;
};

// Some "basic" colors to use in test struct Pictures.
// Note that the ranges '1'-'5', 'A'-'E', and 'P'-'T'
// are (respectively) colors 'r','g','b','c', and 'm'
// with just the red, green, and blue color component values,
// which is useful for defining the expected image from the
// "rgb" transformation.
#define TEST_COLORS \
    { \
      { ' ', 0x000000FF }, \
      { 'r', 0xFF0000FF }, \
      { 'g', 0x00FF00FF }, \
      { 'b', 0x0000FFFF }, \
      { 'c', 0x00FFFFFF }, \
      { 'm', 0xFF00FFFF }, \
      { '1', 0xFF0000FF }, \
      { '2', 0x000000FF }, \
      { '3', 0x000000FF }, \
      { '4', 0x000000FF }, \
      { '5', 0xFF0000FF }, \
      { 'A', 0x000000FF }, \
      { 'B', 0x00FF00FF }, \
      { 'C', 0x000000FF }, \
      { 'D', 0x00FF00FF }, \
      { 'E', 0x000000FF }, \
      { 'P', 0x000000FF }, \
      { 'Q', 0x000000FF }, \
      { 'R', 0x0000FFFF }, \
      { 'S', 0x0000FFFF }, \
      { 'T', 0x0000FFFF }, \
    }

// Expected "basic" colors after grayscale transformation
#define TEST_COLORS_GRAYSCALE \
    { \
      { ' ', 0x000000FF }, \
      { 'r', 0x4E4E4EFF }, \
      { 'g', 0x7F7F7FFF }, \
      { 'b', 0x303030FF }, \
      { 'c', 0xB0B0B0FF }, \
      { 'm', 0x7F7F7FFF }, \
    }

// Data type for the test fixture object.
// This contains data (including Image objects) that
// can be accessed by test functions. This is useful
// because multiple test functions can access the same
// data (so you don't need to create/initialize that
// data multiple times in different test functions.)
typedef struct {
  // smiley-face picture
  struct Picture smiley_pic;

  // original smiley-face Image object
  struct Image *smiley;

  // empty Image object to use for output of
  // transformation on smiley-face image
  struct Image *smiley_out;

  // empty Image object to use for output of rgb
  // transformation on smiley-face image
  struct Image *smiley_rgb_out;

  // a square image (same width/height) to use as a test
  // for the kaleidoscope transformation
  struct Picture sq_test_pic;

   // a square image (same width/height) to use as a test
  // for the kaleidoscope transformation
  struct Picture sq_test_pic_odd;

  // original square Image object
  struct Image *sq_test;

  // original square Image object
  struct Image *sq_test_odd;

  // empty image for output of kaleidoscope transformation
  struct Image *sq_test_out;

  // empty image for output of kaleidoscope transformation
  struct Image *sq_test_out_odd;

} TestObjs;

// Functions to create and clean up a test fixture object
TestObjs *setup( void );
void cleanup( TestObjs *objs );

// Helper functions used by the test code
struct Image *picture_to_img( const struct Picture *pic );
uint32_t lookup_color(char c, const struct ExpectedColor *colors);
bool images_equal( struct Image *a, struct Image *b );
void destroy_img( struct Image *img );

// Test functions
void test_rgb_basic( TestObjs *objs );
void test_grayscale_basic( TestObjs *objs );
void test_fade_basic( TestObjs *objs );
void test_kaleidoscope_basic( TestObjs *objs );

// Test helper functions
void test_getRGBA( TestObjs *objs );
void test_getIntRepresentationOfRGB( TestObjs *objs );
void test_getKal2DRep_Basic( TestObjs *objs );
void test_getKal2DRep_Odd( TestObjs *objs );

int main( int argc, char **argv ) {
  // allow the specific test to execute to be specified as the
  // first command line argument
  if ( argc > 1 )
    tctest_testname_to_execute = argv[1];

  TEST_INIT();

  // Run tests.
  // Make sure you add additional TEST() macro invocations
  // for any additional test functions you add.
  TEST( test_rgb_basic );
  TEST( test_grayscale_basic );
  //TEST( test_fade_basic );
  //TEST( test_kaleidoscope_basic );

  TEST ( test_getRGBA );
  TEST ( test_getIntRepresentationOfRGB );
  //TEST ( test_getKal2DRep_Basic );
  //TEST (test_getKal2DRep_Odd);

  TEST_FINI();
}

////////////////////////////////////////////////////////////////////////
// Test fixture setup/cleanup functions
////////////////////////////////////////////////////////////////////////

TestObjs *setup( void ) {
  TestObjs *objs = (TestObjs *) malloc( sizeof(TestObjs) );

  struct Picture smiley_pic = {
    TEST_COLORS,
    16, // width
    10, // height
    "    mrrrggbc    "
    "   c        b   "
    "  r   r  b   c  "
    " b            b "
    " b            r "
    " g   b    c   r "
    "  c   ggrb   b  "
    "   m        c   "
    "    gggrrbmc    "
    "                "
  };
  objs->smiley_pic = smiley_pic;
  objs->smiley = picture_to_img( &smiley_pic );

  objs->smiley_out = (struct Image *) malloc( sizeof( struct Image ) );
  img_init( objs->smiley_out, objs->smiley->width, objs->smiley->height );

  // the rgb transformation requires an output Image with width
  // and height twice the original image
  objs->smiley_rgb_out = (struct Image *) malloc( sizeof( struct Image ) );
  img_init( objs->smiley_rgb_out, objs->smiley->width * 2, objs->smiley->height * 2 );

  struct Picture sq_test_pic = {
    TEST_COLORS,
    12, // width
    12, // height
    "rrrrrr      "
    " ggggg      "
    "  bbbb      "
    "   mmm      "
    "    cc      "
    "     r      "
    "            "
    "            "
    "            "
    "            "
    "            "
    "            "
    "            "
  };

  struct Picture sq_test_pic_odd = {
    TEST_COLORS,
    11, // width
    11, // height
    "rrrrrr     "
    " ggggg     "
    "  bbbb     "
    "   mmm     "
    "    cc     "
    "     r     "
    "           "
    "           "
    "           "
    "           "
    "           "
    "           "
  };

  objs->sq_test_pic = sq_test_pic;
  objs->sq_test = picture_to_img( &sq_test_pic );
  objs->sq_test_out = (struct Image *) malloc( sizeof( struct Image ) );
  img_init( objs->sq_test_out, objs->sq_test->width, objs->sq_test->height );

  objs->sq_test_pic_odd = sq_test_pic_odd;
  objs->sq_test_odd = picture_to_img( &sq_test_pic_odd );
  objs->sq_test_out_odd = (struct Image *) malloc( sizeof( struct Image ) );
  img_init( objs->sq_test_out_odd, objs->sq_test_odd->width, objs->sq_test_odd->height );
  return objs;
}

void cleanup( TestObjs *objs ) {
  destroy_img( objs->smiley );
  destroy_img( objs->smiley_out );
  destroy_img( objs->smiley_rgb_out );
  destroy_img( objs->sq_test );
  destroy_img( objs->sq_test_out );
  destroy_img( objs->sq_test_out_odd );
  destroy_img( objs->sq_test_odd );

  free( objs );
}

////////////////////////////////////////////////////////////////////////
// Test code helper functions
////////////////////////////////////////////////////////////////////////

struct Image *picture_to_img( const struct Picture *pic ) {
  struct Image *img;

  img = (struct Image *) malloc( sizeof(struct Image) );
  img_init( img, pic->width, pic->height );

  for ( int i = 0; i < pic->height; ++i ) {
    for ( int j = 0; j < pic->width; ++j ) {
      int index = i * img->width + j;
      uint32_t color = lookup_color( pic->data[index], pic->colors );
      img->data[index] = color;
    }
  }

  return img;
}

uint32_t lookup_color(char c, const struct ExpectedColor *colors) {
  for (int i = 0; ; i++) {
    assert(colors[i].c != 0);
    if (colors[i].c == c) {
      return colors[i].color;
    }
  }
}

// Returns true IFF both Image objects are identical
bool images_equal( struct Image *a, struct Image *b ) {
  if ( a->width != b->width || a->height != b->height )
    return false;

  for ( int i = 0; i < a->height; ++i )
    for ( int j = 0; j < a->width; ++j ) {
      int index = i*a->width + j;
      if ( a->data[index] != b->data[index] )
        return false;
    }

  return true;
}

void destroy_img( struct Image *img ) {
  if ( img != NULL )
    img_cleanup( img );
  free( img );
}

////////////////////////////////////////////////////////////////////////
// Test functions
////////////////////////////////////////////////////////////////////////

void test_rgb_basic( TestObjs *objs ) {
  struct Picture smiley_rgb_pic = {
    TEST_COLORS,
    32, // width
    20, // height
    "    mrrrggbc        51112234    "
    "   c        b      4        3   "
    "  r   r  b   c    1   1  3   4  "
    " b            b  3            3 "
    " b            r  3            1 "
    " g   b    c   r  2   3    4   1 "
    "  c   ggrb   b    4   2213   3  "
    "   m        c      5        4   "
    "    gggrrbmc        22211354    "
    "                                "
    "    EAAABBCD        TPPPQQRS    "
    "   D        C      S        R   "
    "  A   A  C   D    P   P  R   S  "
    " C            C  R            R "
    " C            A  R            P "
    " B   C    D   A  Q   R    S   P "
    "  D   BBAC   C    S   QQPR   R  "
    "   E        D      T        S   "
    "    BBBAACED        QQQPPRTS    "
    "                                "
  };

  struct Image *smiley_rgb_expected = picture_to_img( &smiley_rgb_pic );

  imgproc_rgb( objs->smiley, objs->smiley_rgb_out );

  ASSERT( images_equal( smiley_rgb_expected, objs->smiley_rgb_out ) );

  destroy_img( smiley_rgb_expected );
}

void test_grayscale_basic( TestObjs *objs ) {
  struct Picture smiley_grayscale_pic = {
    TEST_COLORS_GRAYSCALE,
    16, // width
    10, // height
    "    mrrrggbc    "
    "   c        b   "
    "  r   r  b   c  "
    " b            b "
    " b            r "
    " g   b    c   r "
    "  c   ggrb   b  "
    "   m        c   "
    "    gggrrbmc    "
    "                "
  };

  struct Image *smiley_grayscale_expected = picture_to_img( &smiley_grayscale_pic );

  imgproc_grayscale( objs->smiley, objs->smiley_out );

  ASSERT( images_equal( smiley_grayscale_expected, objs->smiley_out ) );

  destroy_img( smiley_grayscale_expected );
}

void test_fade_basic( TestObjs *objs ) {
  struct Picture smiley_fade_expected_pic = {
    {
      { ' ', 0x000000ff },
      { 'a', 0x000032ff },
      { 'b', 0x000039ff },
      { 'c', 0x000044ff },
      { 'd', 0x00005dff },
      { 'e', 0x000095ff },
      { 'f', 0x0000a0ff },
      { 'g', 0x0000dbff },
      { 'h', 0x0000f0ff },
      { 'i', 0x003737ff },
      { 'j', 0x003b00ff },
      { 'k', 0x006363ff },
      { 'l', 0x006b6bff },
      { 'm', 0x007a00ff },
      { 'n', 0x008c00ff },
      { 'o', 0x008c8cff },
      { 'p', 0x009900ff },
      { 'q', 0x00a0a0ff },
      { 'r', 0x00e500ff },
      { 's', 0x00efefff },
      { 't', 0x00f000ff },
      { 'u', 0x470000ff },
      { 'v', 0x6b0000ff },
      { 'w', 0x6f0000ff },
      { 'x', 0x820082ff },
      { 'y', 0x990000ff },
      { 'z', 0x990099ff },
      { 'A', 0xa00000ff },
      { 'B', 0xa30000ff },
      { 'C', 0xf40000ff },
    },
    16, 10, // width and height
    "                "
    "   i        c   "
    "  u   y  f   k  "
    " a            d "
    " b            v "
    " j   g    s   w "
    "  l   rtCh   e  "
    "   x        q   "
    "    mnpABfzo    "
    "                "
  };

  struct Image *smiley_fade_expected = picture_to_img( &smiley_fade_expected_pic );

  imgproc_fade( objs->smiley, objs->smiley_out );

  ASSERT( images_equal( smiley_fade_expected, objs->smiley_out ) );

  destroy_img( smiley_fade_expected );
}

void test_kaleidoscope_basic( TestObjs *objs ) {
  struct Picture sq_test_kaleidoscope_expected_pic = {
    TEST_COLORS,
    12, // width
    12, // height
    "rrrrrrrrrrrr"
    "rggggggggggr"
    "rgbbbbbbbbgr"
    "rgbmmmmmmbgr"
    "rgbmccccmbgr"
    "rgbmcrrcmbgr"
    "rgbmcrrcmbgr"
    "rgbmccccmbgr"
    "rgbmmmmmmbgr"
    "rgbbbbbbbbgr"
    "rggggggggggr"
    "rrrrrrrrrrrr"
  };

  struct Image *sq_test_kaleidoscope_expected = picture_to_img( &sq_test_kaleidoscope_expected_pic );

  imgproc_kaleidoscope( objs->sq_test, objs->sq_test_out );

  ASSERT( images_equal( sq_test_kaleidoscope_expected, objs->sq_test_out ) );

  destroy_img( sq_test_kaleidoscope_expected );
}


// Test case for getRGBA
void test_getRGBA( TestObjs *objs ) {
 uint32_t result[4];

  // Test case 1: RGBA(255, 128, 64, 32)
  getRGBA(0xFF804020, result);
  
  ASSERT_SAME(result[0], 0xFF); // Red
  ASSERT_SAME(result[1], 0x80); // Green
  ASSERT_SAME(result[2], 0x40); // Blue
  ASSERT_SAME(result[3], 0x20); // Alpha

  // Test case 2: RGBA(0, 0, 0, 0)
  getRGBA(0x00000000, result);
  ASSERT_SAME(result[0], 0x00);
  ASSERT_SAME(result[1], 0x00);
  ASSERT_SAME(result[2], 0x00);
  ASSERT_SAME(result[3], 0x00);

  // Test case 3: RGBA(255, 255, 255, 255)
  getRGBA(0xFFFFFFFF, result);
  ASSERT_SAME(result[0], 0xFF);
  ASSERT_SAME(result[1], 0xFF);
  ASSERT_SAME(result[2], 0xFF);
  ASSERT_SAME(result[3], 0xFF);

  // Test case 4: RGBA(16, 32, 48, 64)
  getRGBA(0x10203040, result);
  ASSERT_SAME(result[0], 0x10);
  ASSERT_SAME(result[1], 0x20);
  ASSERT_SAME(result[2], 0x30);
  ASSERT_SAME(result[3], 0x40);
  
}

void test_getIntRepresentationOfRGB( TestObjs *objs ) {
    uint32_t result[4];
    // Test case 1: RGBA(255, 128, 64, 32) -> 0xFF804020
    result[0] = 0xFF;
    result[1] = 0x80;
    result[2] = 0x40;
    result[3] = 0x20;
    ASSERT_SAME(getIntRepresentationOfRGB(result), 0xFF804020);

    // Test case 2: RGBA(0, 0, 0, 0) -> 0x00000000
    result[0] = 0x00;
    result[1] = 0x00;
    result[2] = 0x00;
    result[3] = 0x00;
    ASSERT_SAME(getIntRepresentationOfRGB(result), 0x00000000);

    // Test case 3: RGBA(255, 255, 255, 255) -> 0xFFFFFFFF
    result[0] = 0xFF;
    result[1] = 0xFF;
    result[2] = 0xFF;
    result[3] = 0xFF;
    ASSERT_SAME(getIntRepresentationOfRGB(result), 0xFFFFFFFF);

    // Test case 4: RGBA(16, 32, 48, 64) -> 0x10203040
    result[0] = 0x10;
    result[1] = 0x20;
    result[2] = 0x30;
    result[3] = 0x40;
    ASSERT_SAME(getIntRepresentationOfRGB(result), 0x10203040);

    // Test case 5: RGBA(1, 2, 3, 4) -> 0x01020304
    result[0] = 0x01;
    result[1] = 0x02;
    result[2] = 0x03;
    result[3] = 0x04;
    ASSERT_SAME(getIntRepresentationOfRGB(result), 0x01020304);
}

void test_getKal2DRep_Basic(TestObjs *objs){
  struct Picture sq_test_kaleidoscope_expected_pic = {
    TEST_COLORS,
    12, // width
    12, // height
    "rrrrrrrrrrrr"
    "rggggggggggr"
    "rgbbbbbbbbgr"
    "rgbmmmmmmbgr"
    "rgbmccccmbgr"
    "rgbmcrrcmbgr"
    "rgbmcrrcmbgr"
    "rgbmccccmbgr"
    "rgbmmmmmmbgr"
    "rgbbbbbbbbgr"
    "rggggggggggr"
    "rrrrrrrrrrrr"
  };

  //Gets the two 2 array
  struct Image *sq_test_kaleidoscope_expected = picture_to_img( &sq_test_kaleidoscope_expected_pic );
  uint32_t tempResult[objs->sq_test -> width][objs->sq_test -> width];
  getKal2DRep( objs->sq_test -> width, objs->sq_test -> width, objs->sq_test -> width/2, objs->sq_test -> data, tempResult);

  //Turns it into 1 D
  int count = 0;
  for (int i = 0; i < objs->sq_test_out -> height; i++){
    for (int j = 0; j < objs->sq_test_out -> width; j++){
      objs->sq_test_out->data[count++] = tempResult[i][j];
    }
  }

  //Checks that they are the same
  ASSERT( images_equal( sq_test_kaleidoscope_expected, objs->sq_test_out ) );

  destroy_img( sq_test_kaleidoscope_expected );
}

void test_getKal2DRep_Odd(TestObjs *objs){
  struct Picture sq_test_kaleidoscope_expected_pic = {
    TEST_COLORS,
    11, // width
    11, // height
    "rrrrrrrrrrr"
    "rgggggggggg"
    "rgbbbbbbbbg"
    "rgbmmmmmmbg"
    "rgbmccccmbg"
    "rgbmcrrcmbg"
    "rgbmcrrcmbg"
    "rgbmccccmbg"
    "rgbmmmmmmbg"
    "rgbbbbbbbbg"
    "rgggggggggg"
  };

  //Gets the two 2 array
  struct Image *sq_test_kaleidoscope_expected = picture_to_img( &sq_test_kaleidoscope_expected_pic );
  uint32_t tempResult[objs->sq_test_odd -> width + 1][objs->sq_test_odd -> width + 1];
  getKal2DRep( objs->sq_test_odd -> width, objs->sq_test_odd -> width + 1, (objs->sq_test_odd -> width + 1)/2, objs->sq_test_odd -> data, tempResult);

  //Turns it into 1 D
  int count = 0;
  for (int i = 0; i < objs->sq_test_out_odd -> height; i++){
    for (int j = 0; j < objs->sq_test_out_odd -> width; j++){
      objs->sq_test_out_odd->data[count++] = tempResult[i][j];
    }
  }

  //Checks that they are the same
  ASSERT( images_equal( sq_test_kaleidoscope_expected, objs->sq_test_out_odd ) );

  destroy_img( sq_test_kaleidoscope_expected );
}