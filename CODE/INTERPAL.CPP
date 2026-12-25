/*
**	Command & Conquer(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/***********************************************************************************************
 ***             C O N F I D E N T I A L  ---  W E S T W O O D   S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : INTERPAL.CPP                                                 *
 *                                                                                             *
 *                   Programmer : Steve Tall                                                   *
 *                                                                                             *
 *                   Start Date : December 7th 1995                                            *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Overview:                                                                                   *
 *  This module contains functions to allow use of old 320x200 animations on a 640x400 screen  *
 *                                                                                             *
 * Functions:                                                                                  *
 *  Read_Interpolation_Palette -- reads an interpolation palette table from disk               *
 *  Write_Interpolation_Palette -- writes an interpolation palette to disk                     *
 *  Create_Palette_Interpolation_Table -- build the palette interpolation table                *
 *  Increase_Palette_Luminance -- increase the contrast of a palette                           *
 *  Interpolate_2X_Scale -- Stretch a 320x200 graphic buffer into 640x400                      *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "function.h"

BOOL	InterpolationPaletteChanged = FALSE;
/*
extern "C" {
extern void __cdecl Asm_Interpolate (unsigned char* src_ptr ,
						 						unsigned char* dest_ptr ,
												int				lines ,
												int				src_width ,
												int				dest_width);

extern void __cdecl Asm_Interpolate_Line_Double (unsigned char* src_ptr ,
						 						unsigned char* dest_ptr ,
												int				lines ,
												int				src_width ,
												int				dest_width);

extern void __cdecl Asm_Interpolate_Line_Interpolate (unsigned char* src_ptr ,
						 						unsigned char* dest_ptr ,
												int				lines ,
												int				src_width ,
												int				dest_width);
}
*/

unsigned char PaletteInterpolationTable[SIZE_OF_PALETTE][SIZE_OF_PALETTE];
unsigned char *InterpolationPalette;
int	CopyType = 2;


/***********************************************************************************************
 * Read_Interpolatioin_Palette -- reads an interpolation palette table from disk               *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    name of palette file                                                              *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    12/12/95 12:15PM ST : Created                                                            *
 *=============================================================================================*/

void Read_Interpolation_Palette (char const *palette_file_name)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void Read_Interpolation_Palette (char const *palette_file_name)");
#endif
	CCFileClass palette_file(palette_file_name);

	if (palette_file.Is_Available()){
		palette_file.Open(READ);
		palette_file.Read(&PaletteInterpolationTable[0][0],256*256);
		palette_file.Close();
		InterpolationPaletteChanged = FALSE;
	}
}


/***********************************************************************************************
 * Write_Interpolatioin_Palette -- writes an interpolation palette table to disk               *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    name of palette file                                                              *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    12/12/95 12:15PM ST : Created                                                            *
 *=============================================================================================*/

void Write_Interpolation_Palette (char const *palette_file_name)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void Write_Interpolation_Palette (char const *palette_file_name)");
#endif
	CCFileClass palette_file(palette_file_name);

	if (!palette_file.Is_Available()){
		palette_file.Open(WRITE);
		palette_file.Write(&PaletteInterpolationTable[0][0],256*256);
		palette_file.Close();
	}
}


/***************************************************************************
 * CREATE_PALETTE_INTERPOLATION_TABLE                                      *
 *                                                                         *
 * INPUT:                                                                  *
 *                                                                         *
 * OUTPUT:                                                                 *
 *                                                                         *
 * WARNINGS:                                                               *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/06/1995  MG : Created.                                             *
 *=========================================================================*/
void Create_Palette_Interpolation_Table( void )
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void Create_Palette_Interpolation_Table( void )");
#endif
	//Asm_Create_Palette_Interpolation_Table();

	//#if (0)

	int 				i;
	int 				j;
	int 				p;
	unsigned char	*first_palette_ptr;
	unsigned char	*second_palette_ptr;
	unsigned char	*match_pal_ptr;
	int				first_r;
	int				first_g;
	int				first_b;
	int				second_r;
	int				second_g;
	int				second_b;
	int				diff_r;
	int				diff_g;
	int				diff_b;
	int				dest_r;
	int				dest_g;
	int				dest_b;
	int 				distance;
	int 				closest_distance;
	int 				index_of_closest_color;

	//
	// Create an interpolation table for the current palette.
	//
	first_palette_ptr = (unsigned char *) InterpolationPalette;
	for ( i = 0; i < SIZE_OF_PALETTE; i ++ ) {

		//
		// Get the first palette entry's RGB.
		//
		first_r = *first_palette_ptr;
		first_palette_ptr ++;
		first_g = *first_palette_ptr;
		first_palette_ptr ++;
		first_b = *first_palette_ptr;
		first_palette_ptr ++;

		second_palette_ptr = (unsigned char *) InterpolationPalette;
		for  ( j = 0; j < SIZE_OF_PALETTE; j ++ ) {
			//
			// Get the second palette entry's RGB.
			//
			second_r = *second_palette_ptr;
			second_palette_ptr ++;
			second_g = *second_palette_ptr;
			second_palette_ptr ++;
			second_b = *second_palette_ptr;
			second_palette_ptr ++;

			//
			// Now calculate the RGB halfway between the first and second colors.
			//
			dest_r = ( first_r + second_r ) >> 1;
			dest_g = ( first_g + second_g ) >> 1;
			dest_b = ( first_b + second_b ) >> 1;

			//
			// Now find the color in the palette that most closely matches the interpolated color.
			//
			index_of_closest_color = 0;
//			closest_distance = (256 * 256) * 3;
			closest_distance = 500000;
			match_pal_ptr = (unsigned char *) InterpolationPalette;
			for ( p = 0; p < SIZE_OF_PALETTE; p ++ ) {
				diff_r = ( ((int) (*match_pal_ptr)) - dest_r );
				match_pal_ptr ++;
				diff_g = ( ((int) (*match_pal_ptr)) - dest_g );
				match_pal_ptr ++;
				diff_b = ( ((int) (*match_pal_ptr)) - dest_b );
				match_pal_ptr ++;

				distance = ( diff_r * diff_r ) + ( diff_g * diff_g ) + ( diff_b * diff_b );
				if ( distance < closest_distance ) {
					closest_distance = distance;
					index_of_closest_color = p;
				}
			}

			PaletteInterpolationTable[ i ][ j ] = (unsigned char) index_of_closest_color;
		}
	}

	//#endif
	InterpolationPaletteChanged = FALSE;
	return;

}


/***********************************************************************************************
 * Increase_Palette_Luminance -- increase contrast of colours in a palette                     *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    ptr to palette                                                                    *
 *           percentage increase of red                                                        *
 *           percentage increase of green                                                      *
 *           percentage increase of blue                                                       *
 *           cap value for colours                                                             *
 *                                                                                             *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    12/12/95 12:16PM ST : Created                                                            *
 *=============================================================================================*/

void Increase_Palette_Luminance(unsigned char *palette , int red_percentage , int green_percentage , int blue_percentage ,int cap)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void Increase_Palette_Luminance (unsigned char *palette , int red_percentage , int green_percentage , int blue_percentage ,int cap)");
#endif
	unsigned	int	red;
	unsigned	int	green;
	unsigned	int	blue;
	for (int i=0 ; i<SIZE_OF_PALETTE*3 ; i+=3) {
		red 	= (unsigned)*(palette+i);
		green = (unsigned)*(palette+i+1);
		blue	= (unsigned)*(palette+i+2);

		red 	+= red*red_percentage/100;
		green	+= green*green_percentage/100;
		blue	+= blue*blue_percentage/100;

		red 	= MIN (cap,red);
		green	= MIN (cap,green);
		blue	= MIN (cap,blue);

		*(palette+i)	=(unsigned char)red;
		*(palette+i+1)	=(unsigned char)green;
		*(palette+i+2)	=(unsigned char)blue;

	}
}


void InterpolateSingleLine(const unsigned char * source_ptr, unsigned char * dest_ptr, int source_width)
{
	const int pairs = (source_width - 2) / 2;

	unsigned char a;
	unsigned char b;
	unsigned char c;

	for (int i = 0; i < pairs; ++i) {
		a = source_ptr[0];
		b = source_ptr[1];
		c = source_ptr[2];

		dest_ptr[0] = a;
		dest_ptr[1] = PaletteInterpolationTable[b][a];
		dest_ptr[2] = b;
		dest_ptr[3] = PaletteInterpolationTable[c][b];

		source_ptr += 2;
		dest_ptr += 4;
	}

	// Last two pixels plus fadeout.
	a = source_ptr[0];
	b = source_ptr[1];

	dest_ptr[0] = a;
	dest_ptr[1] = PaletteInterpolationTable[b][a];
	dest_ptr[2] = b;
	dest_ptr[3] = PaletteInterpolationTable[0][b];
}

void InterpolateBetweenLines(const unsigned char * source1, const unsigned char * source2, unsigned char * destination, int source_width)
{
	const int count = source_width * 2;
	for (int i = 0; i < count; ++i) {
		destination[i] = PaletteInterpolationTable[source2[i]][source1[i]];
	}
}


/***********************************************************************************************
 * Interpolate_Line_Scanlines -- interpolate a 320x200 buffer to a 640x400 screen              *
 *                                                                                             *
 * INPUT:   src_ptr      -- ptr to source buffer (320x200 image)                               *
 *          dest_ptr     -- ptr to dest buffer (640x400)                                       *
 *          source_lines -- height of source buffer                                            *
 *          source_width -- width of source buffer                                             *
 *          dest_width   -- width of dest buffer                                               *
 *                                                                                             *
 * OUTPUT:      none                                                                           *
 *                                                                                             *
 * Warnings:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/15/1995 ST  : Created.                                                                 *
 *   12/25/2026 MM  : Converted from asm to c++                                                *
 *=============================================================================================*/
void Interpolate_Line_Scanlines(unsigned char* src_ptr, unsigned char* dest_ptr, int source_height, int source_width, int dest_width)
{
	for (int i = 0; i < source_height; ++i) {
		InterpolateSingleLine(src_ptr, dest_ptr, source_width);
		src_ptr += source_width;
		dest_ptr += dest_width * 2;
	}
}


/***********************************************************************************************
 * Interpolate_Line_Double -- interpolate a 320x200 buffer to a 640x400 screen                 *
 *                                                                                             *
 * INPUT:   src_ptr      -- ptr to source buffer (320x200 image)                               *
 *          dest_ptr     -- ptr to dest buffer (640x400)                                       *
 *          source_lines -- height of source buffer                                            *
 *          source_width -- width of source buffer                                             *
 *          dest_width   -- width of dest buffer                                               *
 *                                                                                             *
 * OUTPUT:      none                                                                           *
 *                                                                                             *
 * Warnings:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/15/95 ST : Created.                                                                    *
 *   12/25/2026 MM  : Converted from asm to c++                                                *
 *=============================================================================================*/
void Interpolate_Line_Double(unsigned char* src_ptr, unsigned char* dest_ptr, int source_height, int source_width, int dest_width)
{
	unsigned char* second_line;
	for (int i = 0; i < source_height; ++i) {
		/* Interpolate the source line horizontally. */
		InterpolateSingleLine(src_ptr, dest_ptr, source_width);
		/* Duplicate the interpolated line below it. */
		second_line = dest_ptr + dest_width;
		memcpy(second_line, dest_ptr, source_width * 2);

		/* Advance to the next source line and output double-row. */
		src_ptr += source_width;
		dest_ptr += dest_width * 2;
	}
}


/***********************************************************************************************
 * Interpolate_Line_Interpolate -- interpolate a 320x200 buffer to a 640x400 screen            *
 *                                                                                             *
 * INPUT:   src_ptr      -- ptr to source buffer (320x200 image)                               *
 *          dest_ptr     -- ptr to dest buffer (640x400)                                       *
 *          source_lines -- height of source buffer                                            *
 *          source_width -- width of source buffer                                             *
 *          dest_width   -- width of dest buffer                                               *
 *                                                                                             *
 * OUTPUT:      none                                                                           *
 *                                                                                             *
 * Warnings:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/15/95 ST : Created.                                                                    *
 *   12/25/2026 MM  : Converted from asm to c++                                                *
 *=============================================================================================*/
void Interpolate_Line_Interpolate(unsigned char* src_ptr, unsigned char* dest_ptr, int source_lines, int source_width, int dest_width)
{
	// These buffers hold horizontally interpolated scanlines.
	// Each line is 640 bytes (320 source pixels doubled).
	static unsigned char TopLine[640];
	static unsigned char BottomLine[640];
	static unsigned char LineBuffer[640];
	unsigned char* old_dest;
	unsigned char* next_line;
	unsigned char* last_line;
	int pixel_count;
	old_dest = dest_ptr;
	next_line = TopLine;
	last_line = BottomLine;

	// Number of DWORDs in each horizontally interpolated line.
	pixel_count = source_width >> 1;

	// Process the first source line.
	InterpolateSingleLine(src_ptr, next_line, source_width);
	src_ptr += source_width;
	// Swap line buffers.
	unsigned char* temp = next_line;
	next_line = last_line;
	last_line = temp;
	--source_lines;

	// Process the remaining source lines.
	while (source_lines > 0) {
			// Horizontally interpolate the next source line.
			InterpolateSingleLine(src_ptr, next_line, source_width);
			// Generate the intermediate line between the two.
			InterpolateBetweenLines(last_line, next_line, LineBuffer, source_width);
			// Copy the previous source line.
			// Original assembly uses REP MOVSD.
			memcpy(old_dest, last_line, pixel_count * 4);
			// Copy the vertically interpolated line.
			old_dest += dest_width;
			memcpy(old_dest, LineBuffer, pixel_count * 4);
			// Advance destination to the next pair of output lines.
			old_dest += dest_width;
			// Advance source.
			src_ptr += source_width;
			// Swap line buffers.
			temp = next_line;
			next_line = last_line;
			last_line = temp;

			--source_lines;
	}
	memcpy(old_dest, last_line, pixel_count * 4);

	// Clear the unused line buffer to 0
	memset(next_line, 0, pixel_count * 4);
	// Interpolate between the final source line and background.
	InterpolateBetweenLines(last_line, next_line, LineBuffer, source_width);
	// Advance to the final output line.
	old_dest += dest_width;
	// Copy faded row to final buffer line.
	memcpy(old_dest, LineBuffer, pixel_count * 4);
}


#if( 1 )
/***************************************************************************
 * INTERPOLATE_2X_SCALE                                                    *
 *                                                                         *
 * INPUT:                                                                  *
 *                                                                         *
 * OUTPUT:                                                                 *
 *                                                                         *
 * WARNINGS:                                                               *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/06/1995  MG : Created.                                             *
 *=========================================================================*/
void Interpolate_2X_Scale(GraphicBufferClass *source, GraphicViewPortClass *dest ,char const *palette_file_name)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void Interpolate_2X_Scale( GraphicBufferClass *source, GraphicViewPortClass *dest ,char const *palette_file_name)");
#endif
	unsigned char	*src_ptr;
	unsigned char	*dest_ptr;
	unsigned char	*last_dest_ptr;
	unsigned char	*end_of_source;
	int	src_width;
	int	dest_width;
//	int	width_counter;
	BOOL	source_locked = FALSE;
	BOOL	dest_locked = FALSE;


	/*
	**If a palette table exists on disk then read it in otherwise create it
	*/
	if (InterpolationPaletteChanged) {
		if (palette_file_name){
			Read_Interpolation_Palette(palette_file_name);
		}
		if (InterpolationPaletteChanged) {
			Create_Palette_Interpolation_Table();
		}
	}

	/*
	** Write the palette table to disk so we dont have to create it again next time
	*/
	if (palette_file_name) {
		Write_Interpolation_Palette(palette_file_name);
	}
	if (dest == &SeenBuff) Hide_Mouse();

	Wait_Blit();
	/*
	** Lock video surfaces if requred
	*/
	if (source->Get_IsDirectDraw()) {
		if (!source->Lock()) {
			if (dest == &SeenBuff) Show_Mouse();
			return;
		}
		source_locked = TRUE;
	}
	if (dest->Get_IsDirectDraw()) {
		if (!dest->Lock()) {
			if (source_locked) {
				source->Unlock();
			}
			if (dest == &SeenBuff) Show_Mouse();
			return;
		}
		dest_locked = TRUE;
	}


	//
	// Get pointers to the source and destination buffers.
	//
	src_ptr = (unsigned char *) source->Get_Offset();
	dest_ptr = (unsigned char *) dest->Get_Offset();
	end_of_source = src_ptr + ( source->Get_Width() * source->Get_Height() );

	//
	// Get width of source and dest buffers.
	//
	src_width = source->Get_Width();
	dest_width = dest->Get_Width() + dest->Get_XAdd() + dest->Get_Pitch();
	last_dest_ptr = dest_ptr;

	/*
	** Call the appropriate assembly language copy routine
	*/

	switch (CopyType) {
		case 0:
			Interpolate_Line_Scanlines(src_ptr, dest_ptr, source->Get_Height(), src_width, dest_width);
			break;

		case 1:
			Interpolate_Line_Double(src_ptr, dest_ptr, source->Get_Height(), src_width, dest_width);
			break;

		case 2:
			Interpolate_Line_Interpolate(src_ptr, dest_ptr, source->Get_Height(), src_width, dest_width);
			break;
	}

#if (0)
	//
	// Copy over the first pixel (upper left).
	//
	*dest_ptr = *src_ptr;
	src_ptr ++;
	dest_ptr ++;

	//
	// Scale copy.
	//
	width_counter = 0;
	while ( src_ptr < end_of_source ) {

		//
		// Blend this pixel with the one to the left and place this new color in the dest buffer.
		//
		*dest_ptr = PaletteInterpolationTable[ (*src_ptr) ][ (*( src_ptr - 1 )) ];
		dest_ptr ++;

		//
		// Now place the source pixel into the dest buffer.
		//
		*dest_ptr = *src_ptr;

		src_ptr ++;
		dest_ptr ++;

		width_counter ++;
		if ( width_counter == src_width ) {
			width_counter = 0;
			last_dest_ptr += dest_width;
			dest_ptr = last_dest_ptr;
		}
	}

#endif
	if (source_locked) source->Unlock();
	if (dest_locked) dest->Unlock();
	if (dest == &SeenBuff) Show_Mouse();

}
#endif




