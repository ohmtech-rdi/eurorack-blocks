/*****************************************************************************

      StageLp4.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/dsp/Biquad2x.h"

#include <numbers>



namespace erb
{



class StageLp4
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   inline         StageLp4 (float cutoff_hz, float q = float (std::numbers::sqrt2 / 2.0));
                  StageLp4 (const StageLp4 & rhs) = default;
                  ~StageLp4 () = default;

   inline float   process (float x);



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   Biquad2x       _biquad_2x;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
                  StageLp4 () = delete;
   StageLp4 &     operator = (const StageLp4 & rhs) = delete;
   StageLp4 &     operator = (StageLp4 && rhs) = delete;
   bool           operator == (const StageLp4 & rhs) const = delete;
   bool           operator != (const StageLp4 & rhs) const = delete;



}; // class StageLp4



}  // namespace erb



#include "erb/StageLp4.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
