/*****************************************************************************

      TransSZBilin.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include <array>



namespace erb
{



class TransSZBilin
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   struct Z1p
   {
      std::array <float, 2>
                  z_eq_b;
      std::array <float, 2>
                  z_eq_a;
   };
   using S1p = std::array <double, 2>;

   struct Z2p
   {
      std::array <float, 3>
                  z_eq_b;
      std::array <float, 3>
                  z_eq_a;
   };
   using S2p = std::array <double, 3>;

   static inline double
                  prewarp_freq (double f0, double fs);
   static inline Z1p
                  map_s_to_z (const S1p & s_eq_b, const S1p & s_eq_a, double f0, double fs);
   static inline Z2p
                  map_s_to_z (const S2p & s_eq_b, const S2p & s_eq_a, double f0, double fs);



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
                  TransSZBilin () = delete;
                  TransSZBilin (const TransSZBilin & rhs) = delete;
                  TransSZBilin (TransSZBilin && rhs) = delete;
   TransSZBilin & operator = (const TransSZBilin & rhs) = delete;
   TransSZBilin & operator = (TransSZBilin && rhs) = delete;
   bool           operator == (const TransSZBilin & rhs) const = delete;
   bool           operator != (const TransSZBilin & rhs) const = delete;



}; // class TransSZBilin



}  // namespace erb



#include "erb/dsp/TransSZBilin.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
