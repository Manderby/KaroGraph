Description:
------------
Karo Graph is a simple vector drawing app running on macOS.



Cloning with submodules:
------------------------
Karo Graph requires the the submodule "NALib" which is also
available from the same author on github.

1. Either clone Karo Graph with the following git command:
   
   git clone --recursive https://github.com/Manderby/KaroGraph.git
   
   Or write the following commands:
   
   git clone https://github.com/Manderby/KaroGraph.git
   cd KaroGraph
   git submodule init
   git submodule update

2. Use CMake to create a project from the source directory
   code/KaroGraph



Documentation:
--------------
- Can be found directly within the header files.
- User manual is available online:
  https://manderc.com/apps/karograph/help/index_eng.php



License / Contribute:
---------------------
License: MIT License

The application is published free of charge.

The source code has been made open source in 2026 and is
published under the MIT license. Any copy must include the
aforementioned MIT license and must hence be free of charge.

Take part in the development:

- Watch the programming streams on
  https://www.twitch.tv/manderby52
- Write Issues and take part in the discussions on GitHub.
- Write Emails to karograph@manderc.com.



History:
--------
Karo Graph was developed during the first year of the
newly founded company "Manderim GmbH" and was first
published in 2012 under the name "Hüslipapier" which is
the Swiss German word for "Graph Paper".

It was designed to convert simple flowchart diagrams into
ASCII art with the goal to improve code documentation.

Originally it sold for 10-20$ per copy.

Development stalled in 2015 and the app was made available
free of charge as version 1.4.6

In 2016, development of version 2.0 started with the goal
to include many of the users requests gathered over the
years. This included the move towards true vector graphics,
the addition of customizeable symbols, colors and a newly
designed UI.

In 2017 after a small naming dispute, version 2.0 was
released for 20$ under the new name "Karo Graph". Sales
went mediocre so the price was cut down continuously until
it was published for free in spring 2019. Development had
already halted in May 2018.

In late 2020, Apple released the system version "Big Sur"
with the default graphical framework "Metal" turned on and
OpenGL being deprecated.

This broke the latest version 2.0.6. One-star reviews
flooded in and the downloads plummeted. The app had to be
taken down from the app store.

During only three months, a new version 2.0.7 was developed
which included the "Metal" framework. It was published
with a price tag of 20$ again and sold quite good.

Unfortunately, Karo Graph showed a critical bug on a small
but non-neglectable number of client computers. Therefore,
occasional one-star reviews pointing out the bug made the
reputation of the app plummet and hence the sales declined.

Only by late 2021 with version 2.0.14, the culprit of the
bug could finally be identified and the app did run stable
again. All old reviews were deleted and the ratings could
start to shine again.

Nontheless, sales continued to decline simply because app
development for desktop computers was not a big market
anymore and selling an independent app for more than a few
bucks was just not what customers were ready to pay anymore.

Therefore, in summer 2023, it was decided to release the
app for free for good. Sales went up immediately but by
far not to former numbers achieved during the past free
periods. Over the upcoming years, downloads would continue
to shrink.

But that did not bother the author anymore as publishing
for free also meant freedof from the burden to satisfy
customers.

Therefore, during that time, the author Tobias Stamm
started to stream programming sessions and used the
application as a playground with the goal to get rid of all
old Objective-C code and rewrite the application in plain C
while simultaneoulsy improving his GUI library NALib.

In mid 2025, version 2.1 was released which was devoid of
Objective-C. With that, the way was paved for future
developments, including a version for Windows.

By the end of 2026, the author decided to make Karo Graph
open source under the MIT license.

Development is still ongoing. Streaming is fun.

