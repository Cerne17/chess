#pragma once

enum class Screen
{
  Menu,
  Game,
  Analysis
}; // Valid States

enum class Phase
{
  HumanTurn,
  BotThinking,
  GameOver
}; // in-Game Phases
