/*****************************************************************************

      Parameter.hpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include <algorithm>



namespace erb
{



/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : ctor
==============================================================================
*/

template <typename Formula, typename... Conditioners>
Parameter <Formula, Conditioners...>::Parameter (Conditioners... conditioners) requires std::is_default_constructible_v <Formula>
:  _conditioners (conditioners...)
{
}



/*
==============================================================================
Name : ctor
==============================================================================
*/

template <typename Formula, typename... Conditioners>
Parameter <Formula, Conditioners...>::Parameter (Formula formula, Conditioners... conditioners)
:  _formula (formula)
,  _conditioners (conditioners...)
{
}



/*
==============================================================================
Name : calibrate
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <typename... Affines>
void  Parameter <Formula, Conditioners...>::calibrate (const Affines &... affines)
{
   static_assert (
      sizeof... (Affines) == sizeof... (Conditioners),
      "one affine per conditioner"
   );

   calibrate_conditioners (std::index_sequence_for <Conditioners...> {}, affines...);
}



/*
==============================================================================
Name : process
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <typename... Raws>
void  Parameter <Formula, Conditioners...>::process (const Raws &... raws)
{
   static_assert (
      sizeof... (Raws) == sizeof... (Conditioners),
      "one raw value per conditioner"
   );

   process_conditioners (std::index_sequence_for <Conditioners...> {}, float (raws)...);

   _value = std::clamp (
      std::apply (_formula, std::as_const (_conditioners)),
      0.f, 1.f
   );
}



/*
==============================================================================
Name : operator float
==============================================================================
*/

template <typename Formula, typename... Conditioners>
Parameter <Formula, Conditioners...>::operator float () const
{
   return _value;
}



/*
==============================================================================
Name : changed
==============================================================================
*/

template <typename Formula, typename... Conditioners>
bool  Parameter <Formula, Conditioners...>::changed () const
{
   return changed_conditioners (std::index_sequence_for <Conditioners...> {});
}



/*
==============================================================================
Name : hold
==============================================================================
*/

template <typename Formula, typename... Conditioners>
void  Parameter <Formula, Conditioners...>::hold (float value, StagePotTakeOver::Mode mode)
{
   static_assert (HasHold, "no conditioner with 'hold' (a 'StagePotTakeOver')");

   hold_conditioners (value, mode, std::index_sequence_for <Conditioners...> {});
}



/*
==============================================================================
Name : release
==============================================================================
*/

template <typename Formula, typename... Conditioners>
void  Parameter <Formula, Conditioners...>::release ()
{
   static_assert (HasHold, "no conditioner with 'release' (a 'StagePotTakeOver')");

   release_conditioners (std::index_sequence_for <Conditioners...> {});
}



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : calibrate_conditioners
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <std::size_t... I, typename... Affines>
void  Parameter <Formula, Conditioners...>::calibrate_conditioners (std::index_sequence <I...>, const Affines &... affines)
{
   (std::get <I> (_conditioners).calibrate (affines.factor, affines.offset), ...);
}



/*
==============================================================================
Name : process_conditioners
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <std::size_t... I, typename... Floats>
void  Parameter <Formula, Conditioners...>::process_conditioners (std::index_sequence <I...>, Floats... raws)
{
   (std::get <I> (_conditioners).process (raws), ...);
}



/*
==============================================================================
Name : changed_conditioners
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <std::size_t... I>
bool  Parameter <Formula, Conditioners...>::changed_conditioners (std::index_sequence <I...>) const
{
   return (false || ... || std::get <I> (_conditioners).changed ());
}



/*
==============================================================================
Name : hold_conditioners
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <std::size_t... I>
void  Parameter <Formula, Conditioners...>::hold_conditioners (float value, StagePotTakeOver::Mode mode, std::index_sequence <I...>)
{
   (hold_conditioner (std::get <I> (_conditioners), value, mode), ...);
}



/*
==============================================================================
Name : release_conditioners
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <std::size_t... I>
void  Parameter <Formula, Conditioners...>::release_conditioners (std::index_sequence <I...>)
{
   (release_conditioner (std::get <I> (_conditioners)), ...);
}



/*
==============================================================================
Name : hold_conditioner
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <typename Conditioner>
void  Parameter <Formula, Conditioners...>::hold_conditioner (Conditioner & conditioner, float value, StagePotTakeOver::Mode mode)
{
   if constexpr (Conditioner::HasHold)
   {
      conditioner.hold (value, mode);
   }
}



/*
==============================================================================
Name : release_conditioner
==============================================================================
*/

template <typename Formula, typename... Conditioners>
template <typename Conditioner>
void  Parameter <Formula, Conditioners...>::release_conditioner (Conditioner & conditioner)
{
   if constexpr (Conditioner::HasHold)
   {
      conditioner.release ();
   }
}



}  // namespace erb



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
