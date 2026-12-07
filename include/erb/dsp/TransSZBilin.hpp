/*****************************************************************************

      TransSZBilin.hpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include <cassert>
#include <cmath>
#include <numbers>



namespace erb
{



/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : prewarp_freq
==============================================================================
*/

double   TransSZBilin::prewarp_freq (double f0, double fs)
{
   assert (f0 > 0.0);
   assert (fs > 0.0);
   assert (f0 < fs * 0.5);

   const double f_w = std::tan (f0 * std::numbers::pi / fs);
   assert (f_w > 0.0);

   return f_w;
}



/*
==============================================================================
Name : map_s_to_z
==============================================================================
*/

TransSZBilin::Z1p TransSZBilin::map_s_to_z (const S1p & s_eq_b, const S1p & s_eq_a, double f0, double fs)
{
   const double inv_k = prewarp_freq (f0, fs);
   assert (std::abs (inv_k) > 1e-9);

   // s to z bilinear transform
   const double k = 1.0 / inv_k;

   const double   b1k = s_eq_b [1] * k;
   const double   b1z = s_eq_b [0] - b1k;
   const double   b0z = s_eq_b [0] + b1k;

   const double   a1k = s_eq_a [1] * k;
   const double   a1z = s_eq_a [0] - a1k;
   const double   a0z = s_eq_a [0] + a1k;

   // IIR coefficients
   assert (std::abs (a0z) > 1e-9);
   const double   mult = 1.0 / a0z;

   Z1p ret;

   ret.z_eq_b [0] = float (b0z * mult);
   ret.z_eq_b [1] = float (b1z * mult);

   ret.z_eq_a [0] = float (1);
   ret.z_eq_a [1] = float (a1z * mult);

   return ret;
}



/*
==============================================================================
Name : map_s_to_z
==============================================================================
*/

TransSZBilin::Z2p TransSZBilin::map_s_to_z (const S2p & s_eq_b, const S2p & s_eq_a, double f0, double fs)
{
   const double inv_k = prewarp_freq (f0, fs);
   assert (std::abs (inv_k) > 1e-9);

   // s to z bilinear transform
   const double k = 1.0 / inv_k;
   const double kk = k*k;

   const double   b1k = s_eq_b [1] * k;
   const double   b2kk = s_eq_b [2] * kk;
   const double   b2kk_plus_b0 = b2kk + s_eq_b [0];
   const double   b0z = b2kk_plus_b0 + b1k;
   const double   b2z = b2kk_plus_b0 - b1k;
   const double   b1z = 2 * (s_eq_b [0] - b2kk);

   const double   a1k = s_eq_a [1] * k;
   const double   a2kk = s_eq_a [2] * kk;
   const double   a2kk_plus_a0 = a2kk + s_eq_a [0];
   const double   a0z = a2kk_plus_a0 + a1k;
   const double   a2z = a2kk_plus_a0 - a1k;
   const double   a1z = 2.0 * (s_eq_a [0] - a2kk);

   // IIR coefficients
   assert (std::abs (a0z) > 1e-9);
   const double   mult = 1.0 / a0z;

   Z2p ret;

   ret.z_eq_b [0] = float (b0z * mult);
   ret.z_eq_b [1] = float (b1z * mult);
   ret.z_eq_b [2] = float (b2z * mult);

   ret.z_eq_a [0] = float (1);
   ret.z_eq_a [1] = float (a1z * mult);
   ret.z_eq_a [2] = float (a2z * mult);

   return ret;
}



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



}  // namespace erb



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
