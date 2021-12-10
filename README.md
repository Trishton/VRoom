# VRoom

## Report
<https://docs.google.com/document/d/1LL6MvmDk2cnkHy6MM51WK4-vfSI-g5dssH1IHHOFxmU/edit?usp=sharing>

## Controls

- Desktop

	- WASD to move
	
	- Ctrl to crouch
	
	- Spacebar to jump
	
	- E to interact (with powerups and buttons)
	
- VR

	- Grip (or equivalent) to grab

## Plugins required

- SteamVR Plugin (Built-in to UE4 4.27+ but may need to be enabled)

## Other tools required

- SteamVR and SteamVR compatible HMD for VR

## Known issues with opening in editor

Due to the loading order of the SteamVR plugin in the Unreal Editor, a specific
node will fail to load everytime a new instance of the editor is loaded. This
node is the steamVR skeletal anim node used by both the right hand animation bp
and left hand animation bp. If this node fails to load, this is what the event
graph should look like for both the right hand and left hand animation bp.

![](Images/HandAnimGraph.png)
