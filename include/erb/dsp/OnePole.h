/*****************************************************************************

      OnePole.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



namespace erb
{



class OnePole
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
                  OnePole () = default;
                  OnePole (const OnePole & rhs) = default;
                  ~OnePole () = default;

   inline void    set_lowpass (float sample_rate, float cutoff_hz);
   inline float   process (float x);



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   float          _b0 = 1.f;
   float          _b1 = 0.f;
   float          _a1 = 0.f;

   float          _mem_x = 0.f;
   float          _mem_y = 0.f;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   OnePole &      operator =(const OnePole & rhs) = delete;
   OnePole &      operator = (OnePole && rhs) = delete;
   bool           operator == (const OnePole & rhs) const = delete;
   bool           operator != (const OnePole & rhs) const = delete;



}; // class OnePole



}  // namespace erb



#include "erb/dsp/OnePole.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
