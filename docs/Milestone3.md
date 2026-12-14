# Milestone 3
## Zen Mode
This week I wanted to add a zen mode, which allows a user to type freely without a test set. This is generally a simple concept, just don't add test words when making the TestRunner object! Except... the RenderServer relies on m_testWords.
## RenderServer
This took a rework on how we calculate line breaks & how we calculate the display of words. There is now RenderServer::totalWordCount() which returns the max of testWords and typedWords. This is used in most places testWords was used as a bounds checker, with other checks to preven out of bounds indexing of arrays. I also made some other changes to make sure that during a Zen mode run we don't show the goal in the topbar, and the goal on the bottom is instead how many words were typed.
## Miscellaneous Items
- Cleaned up some warnings regarding signed/unsigned comparisons/arithmetic.
- added tab/shift-tab controls for the popup menu
- fixes on the popup menu regarding super zoomed in screens, making fully hidden options impossible.
