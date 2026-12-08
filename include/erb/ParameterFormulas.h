/*****************************************************************************

      ParameterFormulas.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



namespace erb
{



struct FormulaPot
{
   float          operator () (const auto & pot) const
   {
      return pot;
   }
};

struct FormulaCv
{
   float          operator () (const auto & cv) const
   {
      return cv;
   }
};

struct FormulaCvTrim
{
   float          operator () (const auto & cv, const auto & trim) const
   {
      return cv * trim;
   }
};

struct FormulaPotCv
{
   float          operator () (const auto & pot, const auto & cv) const
   {
      return pot + cv;
   }
};

struct FormulaPotCvTrim
{
   float          operator () (const auto & pot, const auto & cv, const auto & trim) const
   {
      return pot + cv * trim;
   }
};



}  // namespace erb



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
