/*****************************************************************************

      StageChangeDetector.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



namespace erb
{



class StageChangeDetector
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   inline         StageChangeDetector (float threshold = 0.01f);
                  StageChangeDetector (const StageChangeDetector & rhs) = default;
                  ~StageChangeDetector () = default;

   inline float   process (float x, float raw);
   inline bool    changed () const;



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   float          _threshold = 0.f;
   float          _raw = 0.f;
   bool           _changed = false;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   StageChangeDetector &
                  operator = (const StageChangeDetector & rhs) = delete;
   StageChangeDetector &
                  operator = (StageChangeDetector && rhs) = delete;
   bool           operator == (const StageChangeDetector & rhs) const = delete;
   bool           operator != (const StageChangeDetector & rhs) const = delete;



}; // class StageChangeDetector



}  // namespace erb



#include "erb/StageChangeDetector.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
