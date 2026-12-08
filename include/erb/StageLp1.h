/*****************************************************************************

      StageLp1.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/dsp/OnePole.h"



namespace erb
{



class StageLp1
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   inline         StageLp1 (float cutoff_hz);
                  StageLp1 (const StageLp1 & rhs) = default;
                  ~StageLp1 () = default;

   inline float   process (float x);



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   OnePole        _one_pole;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
                  StageLp1 () = delete;
   StageLp1 &     operator = (const StageLp1 & rhs) = delete;
   StageLp1 &     operator = (StageLp1 && rhs) = delete;
   bool           operator == (const StageLp1 & rhs) const = delete;
   bool           operator != (const StageLp1 & rhs) const = delete;



}; // class StageLp1



}  // namespace erb



#include "erb/StageLp1.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
