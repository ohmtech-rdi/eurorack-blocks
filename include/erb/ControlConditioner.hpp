/*****************************************************************************

      ControlConditioner.hpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



namespace erb
{



/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : ctor
==============================================================================
*/

template <typename... Stages>
ControlConditioner <Stages...>::ControlConditioner (Stages... stages)
:  _stages (stages...)
{
}



/*
==============================================================================
Name : calibrate
==============================================================================
*/

template <typename... Stages>
void  ControlConditioner <Stages...>::calibrate (float factor, float offset)
{
   static_assert (HasCalibrate, "no stage with 'calibrate' (a 'StageCalibration')");

   calibrate_stages (factor, offset, std::index_sequence_for <Stages...> {});
}



/*
==============================================================================
Name : process
==============================================================================
*/

template <typename... Stages>
void  ControlConditioner <Stages...>::process (float raw)
{
   _value = process_stages (raw, std::index_sequence_for <Stages...> {});
}



/*
==============================================================================
Name : operator float
==============================================================================
*/

template <typename... Stages>
ControlConditioner <Stages...>::operator float () const
{
   return _value;
}



/*
==============================================================================
Name : changed
==============================================================================
*/

template <typename... Stages>
bool  ControlConditioner <Stages...>::changed () const
{
   return changed_stages (std::index_sequence_for <Stages...> {});
}



/*
==============================================================================
Name : hold
==============================================================================
*/

template <typename... Stages>
void  ControlConditioner <Stages...>::hold (float value, StagePotTakeOver::Mode mode)
{
   static_assert (HasHold, "no stage with 'hold' (a 'StagePotTakeOver')");

   hold_stages (value, mode, std::index_sequence_for <Stages...> {});
}



/*
==============================================================================
Name : release
==============================================================================
*/

template <typename... Stages>
void  ControlConditioner <Stages...>::release ()
{
   static_assert (HasHold, "no stage with 'release' (a 'StagePotTakeOver')");

   release_stages (std::index_sequence_for <Stages...> {});
}



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : calibrate_stages
==============================================================================
*/

template <typename... Stages>
template <std::size_t... I>
void  ControlConditioner <Stages...>::calibrate_stages (float factor, float offset, std::index_sequence <I...>)
{
   (calibrate_stage (std::get <I> (_stages), factor, offset), ...);
}



/*
==============================================================================
Name : process_stages
==============================================================================
*/

template <typename... Stages>
template <std::size_t... I>
float ControlConditioner <Stages...>::process_stages (float raw, std::index_sequence <I...>)
{
   float x = raw;

   ((x = process_stage (std::get <I> (_stages), x, raw)), ...);

   return x;
}



/*
==============================================================================
Name : changed_stages
==============================================================================
*/

template <typename... Stages>
template <std::size_t... I>
bool  ControlConditioner <Stages...>::changed_stages (std::index_sequence <I...>) const
{
   return (false || ... || changed_stage (std::get <I> (_stages)));
}



/*
==============================================================================
Name : hold_stages
==============================================================================
*/

template <typename... Stages>
template <std::size_t... I>
void  ControlConditioner <Stages...>::hold_stages (float value, StagePotTakeOver::Mode mode, std::index_sequence <I...>)
{
   (hold_stage (std::get <I> (_stages), value, mode), ...);
}



/*
==============================================================================
Name : release_stages
==============================================================================
*/

template <typename... Stages>
template <std::size_t... I>
void  ControlConditioner <Stages...>::release_stages (std::index_sequence <I...>)
{
   (release_stage (std::get <I> (_stages)), ...);
}



/*
==============================================================================
Name : calibrate_stage
==============================================================================
*/

template <typename... Stages>
template <typename Stage>
void  ControlConditioner <Stages...>::calibrate_stage (Stage & stage, float factor, float offset)
{
   if constexpr (detail::ConditioningStageWithCalibrate <Stage>)
   {
      stage.calibrate (factor, offset);
   }
}



/*
==============================================================================
Name : process_stage
==============================================================================
*/

template <typename... Stages>
template <typename Stage>
float ControlConditioner <Stages...>::process_stage (Stage & stage, float x, float raw)
{
   if constexpr (detail::ConditioningStageWithRaw <Stage>)
   {
      return stage.process (x, raw);
   }
   else
   {
      return stage.process (x);
   }
}



/*
==============================================================================
Name : changed_stage
==============================================================================
*/

template <typename... Stages>
template <typename Stage>
bool  ControlConditioner <Stages...>::changed_stage (const Stage & stage)
{
   if constexpr (detail::ConditioningStageWithChanged <Stage>)
   {
      return stage.changed ();
   }
   else
   {
      return false;
   }
}



/*
==============================================================================
Name : hold_stage
==============================================================================
*/

template <typename... Stages>
template <typename Stage>
void  ControlConditioner <Stages...>::hold_stage (Stage & stage, float value, StagePotTakeOver::Mode mode)
{
   if constexpr (detail::ConditioningStageWithHold <Stage>)
   {
      stage.hold (value, mode);
   }
}



/*
==============================================================================
Name : release_stage
==============================================================================
*/

template <typename... Stages>
template <typename Stage>
void  ControlConditioner <Stages...>::release_stage (Stage & stage)
{
   if constexpr (detail::ConditioningStageWithHold <Stage>)
   {
      stage.release ();
   }
}



}  // namespace erb



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
