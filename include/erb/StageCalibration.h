/*****************************************************************************

      StageCalibration.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



namespace erb
{



class StageCalibration
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
                  StageCalibration () = default;  // identity until 'calibrate'
                  StageCalibration (const StageCalibration & rhs) = default;
                  ~StageCalibration () = default;

   inline void    calibrate (float factor, float offset);
   inline float   process (float x) const;



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   float          _factor = 1.f;
   float          _offset = 0.f;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   StageCalibration &
                  operator = (const StageCalibration & rhs) = delete;
   StageCalibration &
                  operator = (StageCalibration && rhs) = delete;
   bool           operator == (const StageCalibration & rhs) const = delete;
   bool           operator != (const StageCalibration & rhs) const = delete;



}; // class StageCalibration



}  // namespace erb



#include "erb/StageCalibration.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
