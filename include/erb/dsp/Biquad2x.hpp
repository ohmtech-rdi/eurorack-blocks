/*****************************************************************************

      Biquad2x.hpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/dsp/TransSZBilin.h"



namespace erb
{



/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : set_lowpass
==============================================================================
*/

void  Biquad2x::set_lowpass (float sample_rate, float cutoff_hz, float q)
{
   // analogue prototype
   const TransSZBilin::S2p bs = {1.0, 0.0, 0.0};
   const TransSZBilin::S2p as = {1.0, 1.0 / double (q), 1.0};

   const auto [bz, az] = TransSZBilin::map_s_to_z (
      bs, as, double (cutoff_hz),
      double (sample_rate)
   );

   _b0 = bz [0];
   _b1 = bz [1];
   _b2 = bz [2];
   _a1 = az [1];
   _a2 = az [2];
}



/*
==============================================================================
Name : process
==============================================================================
*/

float Biquad2x::process (float x)
{
   return process (_state_1, process (_state_2, x));
}



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : process
==============================================================================
*/

float Biquad2x::process (State & state, float x) const
{
   const float y
      = _b0 * x + (_b1 * state.x1 + _b2 * state.x2)
      - (_a1 * state.y1 + _a2 * state.y2);

   state.x2 = state.x1;
   state.x1 = x;
   state.y2 = state.y1;
   state.y1 = y;

   return y;
}



}  // namespace erb



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
