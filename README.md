# Space Mission Simulator (C++)

This is a console-based simulation project built in C++ using Object-Oriented Programming concepts. The program simulates a space mission where the user controls a rocket, manages resources, and responds to dynamic events to successfully reach the target destination.

## Overview

The simulator models a mission control system where decisions affect the outcome of the mission. The user interacts through commands such as thrust control, cruising, stabilization, and system repairs while handling random events.

## Features

* Mission system based on difficulty:

  * Easy → Earth Orbit
  * Normal → Moon Mission
  * Hard → Mars Mission

* Mission briefing before launch

* Real-time user actions:

  * Increase thrust
  * Reduce thrust
  * Cruise
  * Stabilize
  * Fire extinguisher
  * Seal fuel leak
  * Repair navigation

* Random events:

  * Fuel leak
  * Engine fire
  * Navigation error
  * Engine overheating
  * Meteor strike

* Positive events:

  * Gravity assist
  * Solar boost
  * Shortcut discovery

* Chained events:

  * Ignoring fuel leak can lead to engine fire

* Continuous damage system

* Score and grading system at mission end

* Failure detection with reason:

  * Fuel exhausted
  * Stability loss

* Mission log tracking actions and events

## Concepts Used

* Encapsulation
* Inheritance
* Polymorphism
* Abstraction
* Event-driven simulation

## How to Run

1. Compile the program:
   g++ projectr.cpp -o mission

2. Run the executable:
   ./mission

## Project Objective

The goal of this project is to demonstrate core C++ and OOP concepts by building a dynamic, decision-based simulation.

## Author

Bhavya Singh
