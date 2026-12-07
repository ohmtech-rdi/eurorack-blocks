/*****************************************************************************

      Biquad2x.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include <numbers>



namespace erb
{



class Biquad2x
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
                  Biquad2x () = default;
                  Biquad2x (const Biquad2x & rhs) = default;
                  ~Biquad2x () = default;

   inline void    set_lowpass (float sample_rate, float cutoff_hz, float q = float (std::numbers::sqrt2 / 2.0));
   inline float   process (float x);



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   struct State
   {
      float       x1 = 0.f;
      float       x2 = 0.f;
      float       y1 = 0.f;
      float       y2 = 0.f;
   };

   inline float   process (State & state, float x) const;

   float          _b0 = 1.f;
   float          _b1 = 0.f;
   float          _b2 = 0.f;
   float          _a1 = 0.f;
   float          _a2 = 0.f;

   State          _state_1;
   State          _state_2;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   Biquad2x &     operator =(const Biquad2x & rhs) = delete;
   Biquad2x &     operator = (Biquad2x && rhs) = delete;
   bool           operator == (const Biquad2x & rhs) const = delete;
   bool           operator != (const Biquad2x & rhs) const = delete;



}; // class Biquad2x



}  // namespace erb



#include "erb/dsp/Biquad2x.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
