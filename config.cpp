class CfgPatches
{
	class sm_garbage
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Gear_Containers"
		};
		magazines[]={};
	};
};

class CfgMods
{
	class sm_garbage
	{
		dir="sm_garbage";
		action="";
		picture="";
		hideName=1;
		hidePicture=1;
		name="sm_garbage";
		credits="lukyll";
		author="lukyll";
		authorID="00000000000000000";
		version="1.0";
		extra=0;
		type="mod";
		dependencies[]=
		{
			"World"
		};
		class defs
		{
			class worldScriptModule
			{
				value="";
				files[]=
				{
					"sm_garbage/scripts/4_World"
				};
			};
		};
	};
};

// Model config (skeleton + lid animation). It must live inside the addon config:
// the runtime reads CfgModels/CfgSkeletons from here, a standalone model.cfg is
// only a source file for binarization.
class CfgSkeletons
{
	class trashcan_skeleton
	{
		skeletonInherit = "";
		isDiscrete = 0;
		skeletonBones[]=
		{
			"lid1"	,""
		};
	};
};
class CfgModels
{
	class Default
	{
		sections[] = {};
		sectionsInherit="";
		skeletonName = "";
	};
	class garbage:Default
	{
		skeletonName="trashcan_skeleton";
		sections[]=
		{
			"zbytek",
			"lid1"
		};
		class Animations
		{
			class Lid1
			{
				type="rotation";
				source="user";
				selection="lid1";
				axis="lid1_axis";
				minValue = 0.0;
				maxValue = 1.0;
				angle0 = 0.0;
				angle1 = -1.5839;
				hideValue = 0.6;
			};
		};
	};
};

class CfgVehicles
{
	class Container_Base;
	class sm_GarbageBase: Container_Base
	{
		scope=0;
		model="\sm_garbage\garbage.p3d";
		allowOwnedCargoManipulation=1;
		itemSize[]={4,8};
		weight=5000;
		repairableWithKits[]={8};
		repairCosts[]={25};
		canBeDigged=0;
		//! Barrel parity: the player stands up to take it into hands and carries it
		//! in the heavy workspace with the 55galDrum pose (see ItemRegisterCallbacks.c).
		heavyItem=1;
		itemBehaviour=0;
		class Cargo
		{
			itemsCargoSize[]={10,10};
		};
		//! Animation source must be declared on the entity itself, otherwise
		//! SetAnimationPhase("Lid1") has nothing to drive (same as vanilla/fridge containers).
		class AnimationSources
		{
			class Lid1
			{
				source = "user";
				initPhase = 0;
				animPeriod = 1.0;
			};
		};
		hiddenSelections[]=
		{
			"zbytek"
		};
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Brown_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"sm_garbage\data\TrashCan_Recycle.rvmat"
		};
	};

	//--------------------------------------------------------------------//

	class sm_GarbageRed: sm_GarbageBase
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Red_co.paa"
		};
	};
	class sm_GarbageGreen: sm_GarbageBase
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Green_co.paa"
		};
	};
	class sm_GarbageYellow: sm_GarbageBase
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Yellow_co.paa"
		};
	};
	class sm_GarbageBrown: sm_GarbageBase
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Brown_co.paa"
		};
	};

	//--------------------------------------------------------------------//

	class sm_GarbageStatic: sm_GarbageBase
	{
		scope=0;
	};
	class sm_GarbageRedStatic: sm_GarbageStatic
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc_static";
		destrType="DestructNo";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Red_co.paa"
		};
	};
	class sm_GarbageGreenStatic: sm_GarbageStatic
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc_static";
		destrType="DestructNo";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Green_co.paa"
		};
	};
	class sm_GarbageYellowStatic: sm_GarbageStatic
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc_static";
		destrType="DestructNo";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Yellow_co.paa"
		};
	};
	class sm_GarbageBrownStatic: sm_GarbageStatic
	{
		scope=2;
		displayName="$STR_sm_garbage_name";
		descriptionShort="$STR_sm_garbage_desc_static";
		destrType="DestructNo";
		hiddenSelectionsTextures[]=
		{
			"sm_garbage\data\Brown_co.paa"
		};
	};
};
