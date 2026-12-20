#include "DishesData.h"
#include <algorithm>
#include <cstring>
#include <vector>

namespace GOTHIC_NAMESPACE
{
	constexpr int ViewUnits = 8192;

	constexpr int Percent(int value)
	{
		return value * ViewUnits / 100;
	}

	constexpr int Left = Percent(7);
	constexpr int JilX = Percent(38);
	constexpr int EatenX = Percent(53);
	constexpr int Right = Percent(93);

	zCPar_Symbol* FindSymbol(const char* name, int type)
	{
		if (!parser || !name || !*name)
			return nullptr;
		auto symbol = parser->GetSymbol(zSTRING(name));
		return symbol && symbol->type == type && (type == zPAR_TYPE_INSTANCE || symbol->ele > 0) ? symbol : nullptr;
	}

	int GetValueInt(const char* name, int fallback = -1)
	{
		int value = fallback;
		if (auto symbol = FindSymbol(name, zPAR_TYPE_INT))
			symbol->GetValue(value, 0);
		return value;
	}

	zSTRING GetValueString(const char* name, const char* fallback)
	{
		zSTRING value;
		if (auto symbol = FindSymbol(name, zPAR_TYPE_STRING))
			symbol->GetValue(value, 0);
		return value.IsEmpty() ? zSTRING(fallback) : value;
	}

	class FoodsView : public zCView
	{
	public:
		FoodsView() : zCView(0, 0, Percent(70), Percent(74))
		{
			SetPos(Percent(15), Percent(13));
			InsertBack("SCROLL_ELEGANT_01.tga");
			SetEnableHandleEvent(false);
		}

		int HandleEvent(int key) override;
	};

	FoodsView* screenFoods = nullptr;
	int menuPage = 0;
	int rowsPerPage = 1;
	oCNpc* menuPlayer = nullptr;
	int previousMovementLock = 0;
	std::vector<const foods::Dish*> availableDishes;
	std::vector<const foods::BonusFood*> availableBonusFoods;

	void RefreshDishes()
	{
		availableDishes.clear();
		availableBonusFoods.clear();
		for (const auto& dish : foods::dishes)
		{
			if (FindSymbol(dish.item, zPAR_TYPE_INSTANCE) && FindSymbol(dish.eaten, zPAR_TYPE_INT))
				availableDishes.push_back(&dish);
		}
		for (const auto& food : foods::bonusFoods)
		{
			if (FindSymbol(food.bonus, zPAR_TYPE_INT))
				availableBonusFoods.push_back(&food);
		}
	}

	int LastPage()
	{
		const int rows = static_cast<int>(availableDishes.size() + availableBonusFoods.size());
		return rows > 0 ? (rows - 1) / rowsPerPage : 0;
	}

	zSTRING Ratio(int current, int total)
	{
		return zSTRING(current) + "/" + zSTRING(total);
	}

	void PrintRight(int y, zSTRING text)
	{
		screenFoods->Print(Right - screenFoods->FontSize(text), y, text);
	}

	void PrintCentered(int x, int y, zSTRING text)
	{
		screenFoods->Print(x - screenFoods->FontSize(text) / 2, y, text);
	}

	zSTRING FitText(zSTRING text, int maxWidth, bool keepEnd = false)
	{
		if (screenFoods->FontSize(text) <= maxWidth)
			return text;
		zSTRING dots = "...";
		const int dotsWidth = screenFoods->FontSize(dots);
		while (text.Length() > 0 && screenFoods->FontSize(text) + dotsWidth > maxWidth)
			text = text.Copied(keepEnd ? 1 : 0, text.Length() - 1);
		return keepEnd ? dots + text : text + dots;
	}

	void PrintStatus(int x, int y, int value, bool polish)
	{
		if (value < 0)
		{
			PrintCentered(x, y, "-");
			return;
		}
		const char* yes = polish ? "Tak" : "Yes";
		const char* no = polish ? "Nie" : "No";
		screenFoods->SetFontColor(value ? GFX_GREEN : GFX_RED);
		PrintCentered(x, y, value ? yes : no);
		screenFoods->SetFontColor(GFX_BLACK);
	}

	void RenderMenu()
	{
		const int language = GetValueInt("GAME_LANGUAGE");
		const bool polish = language > 0 ? language == GetValueInt("LANG_POLISH", 1)
			: PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH;
		const bool hardcore = GetValueInt(foods::hardcoreFoodBonus) > 0;
		const int dishCount = static_cast<int>(availableDishes.size());
		screenFoods->ClrPrintwin();
		screenFoods->SetFont("Font_10_Book.TGA");
		const int bookHeight = screenFoods->FontY();
		screenFoods->SetFont("Font_Default.TGA");
		screenFoods->SetFontColor(GFX_BLACK);

		const int height = (std::max)({Percent(3), bookHeight, screenFoods->FontY()});
		const int step = height + Percent(1) / 2;
		const int countsY = Percent(8);
		const int titlesY = countsY + step;
		const int firstY = titlesY + step + Percent(1);
		const int footerY = Percent(92) - height;
		const int listHeight = footerY - Percent(2) - firstY;
		rowsPerPage = std::clamp(listHeight / step, 1, 20);
		menuPage = (std::min)(menuPage, LastPage());

		int eaten = 0;
		int given = 0;
		int givable = 0;
		for (const auto dish : availableDishes)
		{
			eaten += GetValueInt(dish->eaten) > 0;
			const int jil = GetValueInt(dish->jil);
			givable += jil >= 0;
			given += jil > 0;
		}

		const int deliveryTarget = givable < foods::jilDeliveryLimit ? givable : foods::jilDeliveryLimit;
		PrintCentered(JilX, countsY, Ratio(given, deliveryTarget));
		PrintCentered(EatenX, countsY, Ratio(eaten, dishCount));
		screenFoods->Print(Left, titlesY, polish ? "Nazwa" : "Name");
		PrintCentered(JilX, titlesY, GetValueString("npcname_jil", "Jil"));
		PrintCentered(EatenX, titlesY, polish ? "Zjedzone" : "Eaten");
		PrintRight(titlesY, polish ? "Kod" : "Code");

		const int first = menuPage * rowsPerPage;
		const int rowCount = dishCount + static_cast<int>(availableBonusFoods.size());
		for (int row = 0; row < rowsPerPage && first + row < rowCount; ++row)
		{
			const int index = first + row;
			const int y = firstY + row * listHeight / rowsPerPage;
			screenFoods->SetFont("Font_10_Book.TGA");
			if (index < dishCount)
			{
				const auto& dish = *availableDishes[index];
				screenFoods->Print(Left, y, FitText(GetValueString(dish.name, dish.item), JilX - Left - Percent(4)));
				PrintRight(y, FitText(dish.item, Right - EatenX - Percent(4), true));
				screenFoods->SetFont("Font_Default.TGA");
				PrintStatus(JilX, y, GetValueInt(dish.jil), polish);
				PrintStatus(EatenX, y, GetValueInt(dish.eaten), polish);
			}
			else
			{
				const auto& food = *availableBonusFoods[index - dishCount];
				const zSTRING name = zSTRING(polish ? "Bonus za: " : "Bonus for: ") + GetValueString(food.name, food.item);
				screenFoods->Print(Left, y, FitText(name, EatenX - Left - Percent(2)));
				const char* frequency = food.onlyOnce
					? (polish ? "Raz" : "Once")
					: (polish ? "Wiele razy" : "Repeatable");
				screenFoods->Print(EatenX, y, frequency);
				const int required = hardcore ? food.hardcoreRequired : food.required;
				const int current = GetValueInt(food.bonus);
				if (food.onlyOnce)
					screenFoods->SetFontColor(current >= required ? GFX_GREEN : GFX_RED);
				screenFoods->SetFont("Font_Default.TGA");
				PrintRight(y, Ratio(current, required));
				screenFoods->SetFontColor(GFX_BLACK);
			}
		}

		screenFoods->SetFont("Font_Default.TGA");
		if (givable > deliveryTarget)
			screenFoods->Print(Left, footerY, zSTRING("Limit ") + Ratio(deliveryTarget, givable));
		PrintRight(footerY, zSTRING(polish ? "Bonus HP " : "HP bonus ")
			+ Ratio(GetValueInt(foods::mealBonusCounter), foods::mealBonusRequired));
		screenFoods->PrintCX(footerY, Ratio(menuPage + 1, LastPage() + 1));
		if (menuPage > 0)
			PrintCentered(Percent(41), footerY, "<");
		if (menuPage < LastPage())
			PrintCentered(Percent(59), footerY, ">");
	}

	void CloseMenu()
	{
		if (!menuPlayer)
			return;
		screenFoods->SetEnableHandleEvent(false);
		if (screenFoods->owner)
			screenFoods->owner->RemoveItem(screenFoods);
		if (menuPlayer == player)
			menuPlayer->movlock = previousMovementLock;
		zCCSCamera::playing = false;
		menuPlayer = nullptr;
		if (zinput)
			zinput->ClearKeyBuffer();
	}

	int FoodsView::HandleEvent(int key)
	{
		if (!menuPlayer || !zinput)
			return false;
		if (key == KEY_ESCAPE || key == MOUSE_BUTTONRIGHT)
		{
			CloseMenu();
			return true;
		}

		int next = menuPage;
		if (key == KEY_LEFT || zinput->IsBinded(zLOGICKEY_LEFT, key) || zinput->IsBinded(zLOGICKEY_STRAFELEFT, key))
			--next;
		else if (key == KEY_RIGHT || zinput->IsBinded(zLOGICKEY_RIGHT, key) || zinput->IsBinded(zLOGICKEY_STRAFERIGHT, key))
			++next;
		if (next >= 0 && next <= LastPage() && next != menuPage)
		{
			menuPage = next;
			RenderMenu();
		}
		// Consume input while the scroll is open, including inventory and weapon keys.
		return true;
	}

	bool CanOpenMenu()
	{
		if (!ogame || !player || !screen || ogame->IsOnPause()
			|| !ogame->game_drawall || !ogame->GetShowPlayerStatus()
			|| !FindSymbol(foods::mealBonusCounter, zPAR_TYPE_INT))
			return false;

		const int state = player->GetBodyState();
		if (state != BS_RUN && state != BS_WALK && state != BS_STAND && state != BS_SNEAK)
			return false;

		if (player->IsUnconscious() || player->attribute[NPC_ATR_HITPOINTS] <= 0
			|| !player->IsInFightMode_S(NPC_WEAPON_NONE) || player->inventory2.IsOpen()
			|| player->interactItemCurrentState != -1 || player->interactItem
			|| player->HasBodyStateModifier(BS_MOD_TRANSFORMED)
			|| player->HasBodyStateModifier(BS_MOD_CONTROLLED)
			|| player->HasBodyStateModifier(BS_MOD_CONTROLLING))
			return false;

		for (auto node = zCConsole::active_consoles.next; node; node = node->next)
			if (node->data && node->data->IsVisible())
				return false;

		auto world = ogame->GetWorld();
		return world && (!world->csPlayer || !world->csPlayer->GetPlayingGlobalCutscene())
			&& oCInformationManager::GetInformationManager().HasFinished()
			&& !zCCSCamera::playing
			&& !GetValueInt("ISINCAMERA", 0) && !GetValueInt("ISINFINALBOARDS", 0);
	}

	void OpenMenu()
	{
		RefreshDishes();
		if (availableDishes.empty())
			return;
		if (!screenFoods)
			screenFoods = new FoodsView();
		menuPage = 0;
		menuPlayer = player;
		previousMovementLock = player->movlock;
		player->movlock = true;
		zCCSCamera::playing = true;
		screen->InsertItem(screenFoods);
		screenFoods->SetEnableHandleEvent(true);
		screenFoods->SetHandleEventTop();
		RenderMenu();
		zinput->ClearKeyBuffer();
	}

	int ReadMenuKey()
	{
		const zSTRING name = zoptions->ReadString("ZFOODS_TCOM", "MenuKey", "KEY_LBRACKET");
		if (name.IsEmpty())
			return KEY_LBRACKET;
		const int key = _strnicmp(name.ToChar(), "KEY_", 4) == 0
			? GetValueInt(name.ToChar())
			: zCInput::GetControlValueByName(name);
		return key > 0 && key < MAX_KEYS ? key : KEY_LBRACKET;
	}

	void __fastcall Game_Loop()
	{
		if (menuPlayer)
		{
			if (!ogame || player != menuPlayer || ogame->IsOnPause()
				|| (zinput && zinput->GetMouseButtonToggledRight()))
				CloseMenu();
			return;
		}
		if (!zinput || !zoptions || !parser || !player)
			return;
		static const int menuKey = ReadMenuKey();
		if (zinput->KeyToggled(menuKey) && CanOpenMenu())
			OpenMenu();
	}

	void Game_Exit()
	{
		CloseMenu();
		delete screenFoods;
		screenFoods = nullptr;
		availableDishes.clear();
		availableBonusFoods.clear();
	}

	const foods::Dish* FindDish(const char* item)
	{
		if (!item || !*item)
			return nullptr;
		for (const auto& alias : foods::dishAliases)
			if (_stricmp(item, alias.item) == 0)
			{
				item = alias.canonicalItem;
				break;
			}
		for (const auto& dish : foods::dishes)
			if (_stricmp(item, dish.item) == 0)
				return &dish;
		return nullptr;
	}

	void DrawLetter(oCItem* item, zCViewBase* viewBase)
	{
		if (!item || !item->HasFlag(ITM_CAT_FOOD))
			return;
		auto view = dynamic_cast<zCView*>(viewBase);
		if (!view)
			return;
		const char* itemName = item->GetObjectName().ToChar();
		const auto dish = FindDish(itemName);
		if (!dish)
			return;
		const auto draw = [view](int top, const char* text, const zCOLOR& color)
		{
			zCView letter(6500, top, 8000, top + 2000);
			letter.SetFontColor(color);
			letter.Print(0, 0, text);
			view->InsertItem(&letter);
			letter.Blit();
			view->RemoveItem(&letter);
		};
		// Alternate/weak/quest items share the eaten bonus, but Jil accepts only the canonical item.
		if (_stricmp(itemName, dish->item) == 0 && GetValueInt(dish->jil) == 0)
		{
			const int deliveries = GetValueInt("nob_sellmeal_count");
			if (deliveries >= 0 && deliveries < foods::jilDeliveryLimit)
				draw(5000, "J", zCOLOR(255, 140, 0));
		}
		if (GetValueInt(dish->eaten) == 0)
			draw(900, "B", zCOLOR(241, 196, 15));
	}

	void __fastcall oCItem_RenderItem(oCItem* self, void* vtable, zCWorld* world, zCViewBase* view, float rotate);
	auto Hook_oCItem_RenderItem = Union::CreateHook(
		SIGNATURE_OF(static_cast<void(oCItem::*)(zCWorld*, zCViewBase*, float)>(&oCItem::RenderItem)),
		&oCItem_RenderItem, Union::HookType::Hook_Detours);
	void __fastcall oCItem_RenderItem(oCItem* self, void* vtable, zCWorld* world, zCViewBase* view, float rotate)
	{
		DrawLetter(self, view);
		Hook_oCItem_RenderItem(self, vtable, world, view, rotate);
	}

	auto Partial_zCWorld_Render = Union::CreatePartialHook(reinterpret_cast<void*>(0x006C87EB), &Game_Loop);

	void __fastcall CGameManager_Done(CGameManager* self, void* vtable);
	auto Hook_CGameManager_Done = Union::CreateHook(SIGNATURE_OF(&CGameManager::Done), &CGameManager_Done, Union::HookType::Hook_Detours);
	void __fastcall CGameManager_Done(CGameManager* self, void* vtable)
	{
		Game_Exit();
		Hook_CGameManager_Done(self, vtable);
	}

	void __fastcall oCGame_LoadGame(oCGame* self, void* vtable, int slot, const zSTRING& levelPath);
	auto Hook_oCGame_LoadGame = Union::CreateHook(SIGNATURE_OF(&oCGame::LoadGame), &oCGame_LoadGame, Union::HookType::Hook_Detours);
	void __fastcall oCGame_LoadGame(oCGame* self, void* vtable, int slot, const zSTRING& levelPath)
	{
		CloseMenu();
		Hook_oCGame_LoadGame(self, vtable, slot, levelPath);
	}

	void __fastcall oCGame_LoadSaveGame(oCGame* self, void* vtable, int slot, zBOOL loadGlobals);
	auto Hook_oCGame_LoadSaveGame = Union::CreateHook(SIGNATURE_OF(&oCGame::LoadSavegame), &oCGame_LoadSaveGame, Union::HookType::Hook_Detours);
	void __fastcall oCGame_LoadSaveGame(oCGame* self, void* vtable, int slot, zBOOL loadGlobals)
	{
		CloseMenu();
		Hook_oCGame_LoadSaveGame(self, vtable, slot, loadGlobals);
	}

	void __fastcall oCGame_ChangeLevel(oCGame* self, void* vtable, const zSTRING& levelPath, const zSTRING& startPoint);
	auto Hook_oCGame_ChangeLevel = Union::CreateHook(SIGNATURE_OF(&oCGame::ChangeLevel), &oCGame_ChangeLevel, Union::HookType::Hook_Detours);
	void __fastcall oCGame_ChangeLevel(oCGame* self, void* vtable, const zSTRING& levelPath, const zSTRING& startPoint)
	{
		CloseMenu();
		Hook_oCGame_ChangeLevel(self, vtable, levelPath, startPoint);
	}

	void __fastcall oCGame_Pause(oCGame* self, void* vtable, zBOOL sessionPaused);
	auto Hook_oCGame_Pause = Union::CreateHook(SIGNATURE_OF(&oCGame::Pause), &oCGame_Pause, Union::HookType::Hook_Detours);
	void __fastcall oCGame_Pause(oCGame* self, void* vtable, zBOOL sessionPaused)
	{
		CloseMenu();
		Hook_oCGame_Pause(self, vtable, sessionPaused);
	}
}
