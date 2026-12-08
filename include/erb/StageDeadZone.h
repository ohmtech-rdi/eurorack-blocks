/*****************************************************************************

      StageDeadZone.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



namespace erb
{



class StageDeadZone
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   inline         StageDeadZone (float width);
                  StageDeadZone (const StageDeadZone & rhs) = default;
                  ~StageDeadZone () = default;

   inline float   process (float x) const;



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   float          _width = 0.f;
   float          _mul = 1.f;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
                  StageDeadZone () = delete;
   StageDeadZone &
                  operator = (const StageDeadZone & rhs) = delete;
   StageDeadZone &
                  operator = (StageDeadZone && rhs) = delete;
   bool           operator == (const StageDeadZone & rhs) const = delete;
   bool           operator != (const StageDeadZone & rhs) const = delete;



}; // class StageDeadZone



}  // namespace erb



#include "erb/StageDeadZone.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
