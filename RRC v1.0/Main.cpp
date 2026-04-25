#include "ImGui/ImGui.h"
#include "ImGui/imgui_impl_dx9.h"
#include "ImGui/imgui_impl_win32.h"
#include <d3d9.h>
#include <tchar.h>
#include <iostream>
#include <vector>
#include <Windows.h>
#include <random>
#include <thread>
#include <atomic>
#include "resource.h"
struct Vector1
{
	double x;
	double y;
};

// PYTHON { {0, -5.8} }
// SEMI RIFLE { {0, -1.4} }   
// HMLMG {{0, -1.4}, {-0.39, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}, {-0.73, -1.4}}
// M249 {{0, -1.49}, {0.39375, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.720, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}, {0.0, -1.4900}}
	
// M249 animtime	100.0,
// HMLMG animtime	100.0,
// Python animtime	125.0,
// Semi animtime	175.0
			
std::vector<Vector1> CoorAK = { {0.000000,-2.257792},{0.323242,-2.300758},{0.649593,-2.299759},{0.848786,-2.259034},{1.075408,-2.323947},{1.268491,-2.215956},{1.330963,-2.236556},{1.336833,-2.218203},{1.505516,-2.143454},{1.504423,-2.233091},{1.442116,-2.270194},{1.478543,-2.204318},{1.392874,-2.165817},{1.480824,-2.177887},{1.597069,-2.270915},{1.449996,-2.145893},{1.369179,-2.270450},{1.582363,-2.298334},{1.516872,-2.235066},{1.498249,-2.238401},{1.465769,-2.331642},{1.564812,-2.242621},{1.517519,-2.303052},{1.422433,-2.211946},{1.553195,-2.248043},{1.510463,-2.285327},{1.553878,-2.240047},{1.520380,-2.221839},{1.553878,-2.240047},{1.553195,-2.248043} };
std::vector<Vector1> CoorLR = { {0.000000,-2.052616},{0.055584,-1.897695},{-0.247226,-1.863222},{-0.243871,-1.940010},{0.095727,-1.966751},{0.107707,-1.885520},{0.324888,-1.946722},{-0.181137,-1.880342},{0.162399,-1.820107},{-0.292076,-1.994940},{0.064575,-1.837156},{-0.126699,-1.887880},{-0.090568,-1.832799},{0.065338,-1.807480},{-0.197343,-1.705888},{-0.216561,-1.785949},{0.042567,-1.806371},{-0.065534,-1.757623},{0.086380,-1.904010},{-0.097326,-1.969296},{-0.213034,-1.850288},{-0.017790,-1.730867},{-0.045577,-1.783686},{-0.053309,-1.886260},{0.055072,-1.793076},{-0.091874,-1.921906},{-0.033719,-1.796160},{0.266464,-1.993952},{0.079090,-1.921165} };
std::vector<Vector1> CoorMP5 = { {0.125361,-1.052446},{-0.099548,-0.931548},{0.027825,-0.954094},{-0.013715,-0.851504},{-0.007947,-1.070579},{0.096096,-1.018017},{-0.045937,-0.794216},{0.034316,-1.112618},{-0.003968,-0.930040},{-0.009403,-0.888503},{0.140813,-0.970807},{-0.015052,-1.046551},{0.095699,-0.860475},{-0.269643,-1.038896},{0.000285,-0.840478},{0.018413,-1.038126},{0.099191,-0.851701},{0.199659,-0.893041},{-0.082660,-1.069278},{0.006826,-0.881493},{0.091709,-1.150956},{-0.108677,-0.965513},{0.169612,-1.099499},{-0.038244,-1.120084},{-0.085513,-0.876956},{0.136279,-1.047589},{0.196392,-1.039977},{-0.152513,-1.209291},{-0.214510,-0.956648},{0.034276,-0.095177} };
std::vector<Vector1> CoorSMG = { {-0.114414,-0.680635},{0.008685,-0.676597},{0.010312,-0.682837},{0.064825,-0.691344},{0.104075,-0.655617},{-0.088118,-0.660429},{0.089906,-0.675183},{0.037071,-0.632623},{0.178466,-0.634737},{0.034653,-0.669444},{-0.082658,-0.664827},{0.025551,-0.636631},{0.082413,-0.647118},{-0.123305,-0.662104},{0.028164,-0.662354},{-0.117345,-0.693474},{-0.268777,-0.661122},{-0.053086,-0.677493},{0.004238,-0.647037},{0.014169,-0.551440},{-0.009907,-0.552079},{0.044076,-0.577694},{-0.043187,-0.549581} };
std::vector<Vector1> CoorTHOMP = { {-0.114413,-0.680635},{0.008686,-0.676598},{0.010312,-0.682837},{0.064825,-0.691345},{0.104075,-0.655618},{-0.088118,-0.660429},{0.089906,-0.675183},{0.037071,-0.632623},{0.178465,-0.634737},{0.034654,-0.669443},{-0.082658,-0.664826},{0.025550,-0.636631},{0.082414,-0.647118},{-0.123305,-0.662104},{0.028164,-0.662354},{-0.117346,-0.693475},{-0.268777,-0.661123},{-0.053086,-0.677493},{0.04238,-0.647038}, {0.04238,-0.647038} };
std::vector<double> MTimeAK = { 121.96149709966872,92.6333814724611,138.60598637206294,113.37874368443146,66.25151186427745,66.29530438019354,75.9327831420658,85.05526144256157,
89.20256669256554,86.68010184667988,78.82145888317788,70.0451048111144,60.85979604582978,59.51642457624619,71.66762996283607,86.74060009403034,98.3363599080854,104.34161954944257,
104.09299204005345,97.58780746901739,85.48062700875559,70.4889202349561,56.56417811530545,47.386907899993936,56.63787408680247,91.5937793023631,112.38667610336424,111.39338971888095,
87.5067801164596 };
// Per-weapon timing data, derived from Rust's documented rate of fire (RPM).
// WaitTime is the base inter-shot delay in milliseconds (60000 / RPM).
// FireRateMod is Rust's "fire rate" multiplier (Rust uses 0.97 for some weapons internally,
//   but 1.0 is correct for client-side compensation).
namespace WeaponBase {
	struct WeaponTiming {
		double WaitTime;   // ms between shots
		double RPM;        // for reference / UI
		const char* Name;
	};
	// AK-47:        ~462.857 RPM → 129.63 ms
	// LR-300:       500 RPM     → 120.00 ms
	// MP5:          700 RPM     → 85.71  ms
	// Custom SMG:   800 RPM     → 75.00  ms
	// Thompson:     400 RPM     → 150.00 ms
	constexpr WeaponTiming WTAK    = { 129.63, 462.857, "AK-47"    };
	constexpr WeaponTiming WTLR    = { 120.00, 500.000, "LR-300"   };
	constexpr WeaponTiming WTMP5   = { 85.71,  700.000, "MP5"      };
	constexpr WeaponTiming WTSMG   = { 75.00,  800.000, "SMG"      };
	constexpr WeaponTiming WTTHOMP = { 150.00, 400.000, "Thompson" };
}
namespace ModData {
	struct {
		double Scope8X = 4.76;
		double ScopeHOLO = 1.2;
		double ScopeHAND = 0.8;
		double ScopeNONE = 1.0;
	}Scope;
	struct {
		double BarrelSILEN = 0.8;
		double BarrelNONE = 1.0;
	}Barrel;
}

enum WeaponType { NONE = 0, AK = 1, LR = 2, MP5 = 3, SMG = 4, THOMP = 5 };
enum ScopeType { SCOPE_NONE = 0, SCOPE_8X = 1, SCOPE_HOLO = 2, SCOPE_HAND = 3 };

std::atomic<WeaponType> CurrentWeapon{NONE};
std::atomic<ScopeType> CurrentScope{SCOPE_NONE};
std::atomic<bool> ModSILEN{false};
std::atomic<bool> ScriptEnabled{false};
std::atomic<bool> g_WorkerRunning{true};

float Sensitivity = 1.0f; 
int FOV = 90;
std::string wptext = "-", scptext = "-", brltext = "-";
float g_RGBHue = 0.0f;

// Per-weapon timing offset in ms (slider-tunable). Compensates for system-specific
// input lag / FPS jitter. Negative = fire faster, positive = fire slower.
float TimingOffset = 0.0f;
// Multiplier applied on top of base WaitTime (1.0 = no change).
float TimingScale = 1.0f;


ImVec4 HSVtoRGB(float h, float s, float v) {
	h = fmodf(h, 360.0f);
	if (h < 0) h += 360.0f;
	float c = v * s;
	float x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f));
	float m = v - c;
	float r = 0, g = 0, b = 0;
	if (h < 60) { r = c; g = x; b = 0; }
	else if (h < 120) { r = x; g = c; b = 0; }
	else if (h < 180) { r = 0; g = c; b = x; }
	else if (h < 240) { r = 0; g = x; b = c; }
	else if (h < 300) { r = x; g = 0; b = c; }
	else { r = c; g = 0; b = x; }
	return ImVec4(r + m, g + m, b + m, 1.0f);
}

void SleepTime(int wt)
{
	if (wt <= 0) return;
	Sleep(wt);
}

void SlowRec(double wt, double ct, int x1, int y1) {
	int steps = (int)ct;
	if (steps <= 0) return;
	int x_ = 0, y_ = 0;
	for (int i = 1; i <= steps; ++i) {
		int xI = i * x1 / steps;
		int yI = i * y1 / steps;
		
		INPUT input = {};
		input.type = INPUT_MOUSE;
		input.mi.dx = xI - x_;
		input.mi.dy = yI - y_;
		input.mi.dwFlags = MOUSEEVENTF_MOVE;
		SendInput(1, &input, sizeof(INPUT));
		
		SleepTime(1);
		x_ = xI; y_ = yI;
	}
	SleepTime((int)wt - steps);
}
double BarrelData() {
	if (!ModSILEN.load())
		return ModData::Barrel.BarrelNONE;
	
	ScopeType scope = CurrentScope.load();
	if (scope == SCOPE_HAND || scope == SCOPE_HOLO)
		return 0.75;
	if (scope == SCOPE_8X)
		return 1.46;
	if (CurrentWeapon.load() == SMG)
		return 0.85;
	
	return ModData::Barrel.BarrelSILEN;
}
double ScopeData() {
	WeaponType wp = CurrentWeapon.load();
	bool isSmgOrThomp = (wp == SMG || wp == THOMP);
	switch (CurrentScope.load()) {
		case SCOPE_8X:
			return isSmgOrThomp ? ModData::Scope.Scope8X + 0.75 : ModData::Scope.Scope8X;
		case SCOPE_HAND:
			return isSmgOrThomp ? ModData::Scope.ScopeHAND + 0.1 : ModData::Scope.ScopeHAND;
		case SCOPE_HOLO:
			return isSmgOrThomp ? ModData::Scope.ScopeHOLO + 0.3 : ModData::Scope.ScopeHOLO;
		default:
			return ModData::Scope.ScopeNONE;
	}
}
namespace NowWP {
	const std::vector<Vector1>* GetWeaponCoordinates() {
		switch (CurrentWeapon.load()) {
			case AK: return &CoorAK;
			case LR: return &CoorLR;
			case MP5: return &CoorMP5;
			case SMG: return &CoorSMG;
			case THOMP: return &CoorTHOMP;
			default: return nullptr;
		}
	}
	
	double GetCoordinate(int mermi, bool isX) {
		const std::vector<Vector1>* coords = GetWeaponCoordinates();
		if (!coords || mermi < 0 || mermi >= (int)coords->size()) return 0;
		return isX ? (*coords)[mermi].x : (*coords)[mermi].y;
	}
	
	double CalculateMovement(int mermi, bool isX) {
		double coord = GetCoordinate(mermi, isX);
		if (coord == 0) return 0;
		
		double scope = ScopeData();
		double barrel = BarrelData();
		bool controlPressed = GetAsyncKeyState(VK_CONTROL) & 0x8000;
		double sensitivityMult = controlPressed ? (Sensitivity * 2) : Sensitivity;
		double divisor = -0.03 * sensitivityMult * 3.0 * (FOV / 100.0);
		
		return (coord * scope * barrel) / divisor;
	}
	
	double x(int mermi) {
		return CalculateMovement(mermi, true);
	}
	
	double y(int mermi) {
		return CalculateMovement(mermi, false);
	}
	double BaseWaitTime() {
		switch (CurrentWeapon.load()) {
			case AK:    return WeaponBase::WTAK.WaitTime;
			case LR:    return WeaponBase::WTLR.WaitTime;
			case MP5:   return WeaponBase::WTMP5.WaitTime;
			case THOMP: return WeaponBase::WTTHOMP.WaitTime;
			case SMG:   return WeaponBase::WTSMG.WaitTime;
			default:    return 0;
		}
	}
	
	// Apply user-tunable scale + offset, clamp to a sane minimum
	double ApplyTuning(double base) {
		if (base <= 0.0) return 0.0;
		double v = base * (double)TimingScale + (double)TimingOffset;
		return v < 5.0 ? 5.0 : v;
	}
	
	double Delaying() {
		return ApplyTuning(BaseWaitTime());
	}
	
	// Per-bullet timing for AK is given as a fraction of its base WaitTime,
	// preserving the existing micro-pattern when the user tunes the base value.
	double DelayingMulti(int mermi) {
		WeaponType wp = CurrentWeapon.load();
		if (wp == AK && mermi >= 0 && mermi < (int)MTimeAK.size()) {
			constexpr double AK_REF = 133.3333; // original base used to author MTimeAK
			double ratio = MTimeAK[mermi] / AK_REF;
			return ApplyTuning(WeaponBase::WTAK.WaitTime * ratio);
		}
		return Delaying();
	}
	
	int BulletCheck() {
		const std::vector<Vector1>* coords = GetWeaponCoordinates();
		return (coords && !coords->empty()) ? (int)coords->size() - 1 : 0;
	}
	
	bool WPCheck() {
		return CurrentWeapon.load() != NONE;
	}
};
bool MainFunc() {
	while (g_WorkerRunning.load()) {
		if (ScriptEnabled.load()) {
			bool weaponActive = NowWP::WPCheck();
			bool leftPressed = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
			bool rightPressed = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
			
			if (weaponActive && leftPressed && rightPressed)
			{
				int bulletCount = NowWP::BulletCheck();
				int delayTime = (int)NowWP::Delaying();
				
				for (int i = 0; i <= bulletCount && g_WorkerRunning.load() && (GetAsyncKeyState(VK_LBUTTON) & 0x8000) && (GetAsyncKeyState(VK_RBUTTON) & 0x8000); i++)
				{
					int delayMulti = (int)NowWP::DelayingMulti(i);
					SlowRec(delayTime, delayMulti, (int)NowWP::x(i), (int)NowWP::y(i));
				}
			}
		}
		Sleep(10);
	}
	return false;
}

static LPDIRECT3D9              g_pD3D = NULL;
static LPDIRECT3DDEVICE9        g_pd3dDevice = NULL;
static D3DPRESENT_PARAMETERS    g_d3dpp = {};
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void ResetDevice();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

int main()
{
	SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
	HANDLE hThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainFunc, 0, 0, 0);
	HICON hIcon = LoadIcon(GetModuleHandle(NULL), MAKEINTRESOURCE(IDI_ICON1));
	WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(NULL), hIcon, NULL, NULL, NULL, _T("Main"), hIcon };
	::RegisterClassEx(&wc);
	HWND hwnd = ::CreateWindow(wc.lpszClassName, _T("Rust Recoil Control"), WS_OVERLAPPEDWINDOW, 0, 0, 50, 50, NULL, NULL, wc.hInstance, NULL);
	if (hwnd) {
		SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
		SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);
	}
	::ShowWindow(::GetConsoleWindow(), SW_HIDE);
	if (!CreateDeviceD3D(hwnd))
	{
		CleanupDeviceD3D();
		::DestroyWindow(hwnd);
		::UnregisterClass(wc.lpszClassName, wc.hInstance);
		g_WorkerRunning.store(false);
		if (hThread) { WaitForSingleObject(hThread, 2000); CloseHandle(hThread); }
		return 1;
	}
	::ShowWindow(hwnd, SW_HIDE);
	::UpdateWindow(hwnd);
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
	
	ImGui::StyleColorsDark();
	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowRounding = 6.0f;
	style.FrameRounding = 4.0f;
	style.GrabRounding = 4.0f;
	style.PopupRounding = 4.0f;
	style.ScrollbarRounding = 4.0f;
	style.TabRounding = 4.0f;
	style.ChildRounding = 4.0f;
	style.WindowBorderSize = 1.0f;
	style.FrameBorderSize = 0.0f;
	style.WindowPadding = ImVec2(16, 16);
	style.FramePadding = ImVec2(8, 5);
	style.ItemSpacing = ImVec2(8, 8);
	style.ItemInnerSpacing = ImVec2(6, 4);
	style.ScrollbarSize = 12.0f;
	style.GrabMinSize = 10.0f;
	
	ImVec4 bg       = ImVec4(0.157f, 0.165f, 0.204f, 1.0f);
	ImVec4 bgDark   = ImVec4(0.125f, 0.133f, 0.165f, 1.0f);
	ImVec4 bgLight  = ImVec4(0.196f, 0.208f, 0.251f, 1.0f);
	ImVec4 border   = ImVec4(0.220f, 0.235f, 0.290f, 1.0f);
	ImVec4 text     = ImVec4(0.671f, 0.698f, 0.749f, 1.0f);
	ImVec4 textBr   = ImVec4(0.878f, 0.886f, 0.906f, 1.0f);
	ImVec4 accent   = ImVec4(0.380f, 0.686f, 0.937f, 1.0f);
	ImVec4 accentDk = ImVec4(0.300f, 0.580f, 0.850f, 1.0f);
	ImVec4 green    = ImVec4(0.596f, 0.765f, 0.475f, 1.0f);
	ImVec4 red      = ImVec4(0.878f, 0.404f, 0.404f, 1.0f);
	ImVec4 frame    = ImVec4(0.176f, 0.188f, 0.231f, 1.0f);
	ImVec4 frameHov = ImVec4(0.220f, 0.235f, 0.290f, 1.0f);
	
	style.Colors[ImGuiCol_Text]                  = textBr;
	style.Colors[ImGuiCol_TextDisabled]          = ImVec4(0.40f, 0.42f, 0.47f, 1.0f);
	style.Colors[ImGuiCol_WindowBg]              = bg;
	style.Colors[ImGuiCol_ChildBg]               = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	style.Colors[ImGuiCol_PopupBg]               = bgDark;
	style.Colors[ImGuiCol_Border]                = border;
	style.Colors[ImGuiCol_BorderShadow]          = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	style.Colors[ImGuiCol_FrameBg]               = frame;
	style.Colors[ImGuiCol_FrameBgHovered]        = frameHov;
	style.Colors[ImGuiCol_FrameBgActive]         = bgLight;
	style.Colors[ImGuiCol_TitleBg]               = bgDark;
	style.Colors[ImGuiCol_TitleBgActive]         = bgDark;
	style.Colors[ImGuiCol_TitleBgCollapsed]      = bgDark;
	style.Colors[ImGuiCol_MenuBarBg]             = bgDark;
	style.Colors[ImGuiCol_ScrollbarBg]           = bgDark;
	style.Colors[ImGuiCol_ScrollbarGrab]         = bgLight;
	style.Colors[ImGuiCol_ScrollbarGrabHovered]  = border;
	style.Colors[ImGuiCol_ScrollbarGrabActive]   = accent;
	style.Colors[ImGuiCol_CheckMark]             = accent;
	style.Colors[ImGuiCol_SliderGrab]            = accent;
	style.Colors[ImGuiCol_SliderGrabActive]      = accentDk;
	style.Colors[ImGuiCol_Button]                = frame;
	style.Colors[ImGuiCol_ButtonHovered]         = frameHov;
	style.Colors[ImGuiCol_ButtonActive]          = accent;
	style.Colors[ImGuiCol_Header]                = frame;
	style.Colors[ImGuiCol_HeaderHovered]         = frameHov;
	style.Colors[ImGuiCol_HeaderActive]          = accent;
	style.Colors[ImGuiCol_Separator]             = border;
	style.Colors[ImGuiCol_SeparatorHovered]      = accent;
	style.Colors[ImGuiCol_SeparatorActive]       = accent;
	style.Colors[ImGuiCol_ResizeGrip]            = ImVec4(accent.x, accent.y, accent.z, 0.20f);
	style.Colors[ImGuiCol_ResizeGripHovered]     = ImVec4(accent.x, accent.y, accent.z, 0.60f);
	style.Colors[ImGuiCol_ResizeGripActive]      = accent;
	style.Colors[ImGuiCol_Tab]                   = bgDark;
	style.Colors[ImGuiCol_TabHovered]            = frameHov;
	style.Colors[ImGuiCol_TabActive]             = bg;
	style.Colors[ImGuiCol_TabUnfocused]          = bgDark;
	style.Colors[ImGuiCol_TabUnfocusedActive]    = bg;
	style.Colors[ImGuiCol_PlotLines]             = accent;
	style.Colors[ImGuiCol_PlotLinesHovered]      = red;
	style.Colors[ImGuiCol_PlotHistogram]         = green;
	style.Colors[ImGuiCol_PlotHistogramHovered]  = accent;
	style.Colors[ImGuiCol_TextSelectedBg]        = ImVec4(accent.x, accent.y, accent.z, 0.25f);
	style.Colors[ImGuiCol_DragDropTarget]        = accent;
	style.Colors[ImGuiCol_NavHighlight]          = accent;
	style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.70f);
	
	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX9_Init(g_pd3dDevice);
	bool done = false;
	while (!done)
	{
		MSG msg;
		while (::PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
		{
			::TranslateMessage(&msg);
			::DispatchMessage(&msg);
			if (msg.message == WM_QUIT)
				done = true;
		}
		if (done)
			break;
		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		{
			ImGui::SetNextWindowSize(ImVec2(450, 520), ImGuiCond_FirstUseEver);
			ImGui::Begin("Rust Recoil Control", nullptr, ImGuiWindowFlags_NoCollapse);
			{
				ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 10));
				
				ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4, 4));
				ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(2, 0));
				
				ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() - 72, 6));
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.24f, 0.29f, 1.0f));
				if (ImGui::Button("_", ImVec2(28, 22))) {
					ShowWindow(GetActiveWindow(), SW_MINIMIZE);
				}
				ImGui::SameLine();
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.878f, 0.404f, 0.404f, 0.6f));
				if (ImGui::Button("X", ImVec2(28, 22))) {
					done = true;
				}
				ImGui::PopStyleColor(3);
				ImGui::PopStyleVar(2);
				
				ImGui::Spacing();
				
				if (ScriptEnabled.load()) {
					ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.596f, 0.765f, 0.475f, 0.25f));
					ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.596f, 0.765f, 0.475f, 0.40f));
					ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.596f, 0.765f, 0.475f, 0.55f));
					ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.596f, 0.765f, 0.475f, 1.0f));
					if (ImGui::Button("ACTIVE", ImVec2(-1, 36))) {
						ScriptEnabled = false;
					}
					ImGui::PopStyleColor(4);
				} else {
					ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.878f, 0.404f, 0.404f, 0.20f));
					ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.878f, 0.404f, 0.404f, 0.35f));
					ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.878f, 0.404f, 0.404f, 0.50f));
					ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.878f, 0.404f, 0.404f, 1.0f));
					if (ImGui::Button("INACTIVE", ImVec2(-1, 36))) {
						ScriptEnabled = true;
					}
					ImGui::PopStyleColor(4);
				}
				
				ImGui::Spacing();
				ImGui::TextColored(ImVec4(0.380f, 0.686f, 0.937f, 1.0f), "Settings");
				ImGui::Separator();
				ImGui::Spacing();
				ImGui::SliderFloat("Sensitivity", &Sensitivity, 0.05f, 1.0f, "%.3f");
				ImGui::SliderInt("FOV", &FOV, 65, 90);
				
				ImGui::Spacing();
				ImGui::TextColored(ImVec4(0.380f, 0.686f, 0.937f, 1.0f), "Timing");
				ImGui::Separator();
				ImGui::Spacing();
				ImGui::SliderFloat("Scale", &TimingScale, 0.80f, 1.20f, "%.3fx");
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Multiplier on base inter-shot delay.\n1.0 = exact in-game RPM.");
				ImGui::SliderFloat("Offset", &TimingOffset, -20.0f, 20.0f, "%.1f ms");
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Constant ms added to every shot delay.\nUseful to compensate for input lag.");
				
				// Live readout of the resulting delay for the active weapon
				{
					double base = NowWP::BaseWaitTime();
					double effective = NowWP::Delaying();
					if (base > 0.0) {
						ImGui::TextDisabled("Base: %.2f ms (%.0f RPM)  -> %.2f ms (%.0f RPM)",
							base, 60000.0 / base,
							effective, 60000.0 / effective);
					} else {
						ImGui::TextDisabled("No weapon selected");
					}
				}
				if (ImGui::SmallButton("Reset Timing")) {
					TimingScale = 1.0f;
					TimingOffset = 0.0f;
				}
				
				ImGui::Spacing();
				ImGui::TextColored(ImVec4(0.878f, 0.557f, 0.337f, 1.0f), "Weapons");
				ImGui::Separator();
				ImGui::Spacing();
				
				float bw = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x * 2) / 3;
				if (ImGui::Button("AK-47", ImVec2(bw, 30))) {
					CurrentWeapon = AK; wptext = "AK-47";
				}
				ImGui::SameLine();
				if (ImGui::Button("LR-300", ImVec2(bw, 30))) {
					CurrentWeapon = LR; wptext = "LR-300";
				}
				ImGui::SameLine();
				if (ImGui::Button("MP5", ImVec2(bw, 30))) {
					CurrentWeapon = MP5; wptext = "MP5";
				}
				if (ImGui::Button("SMG", ImVec2(bw, 30))) {
					CurrentWeapon = SMG; wptext = "SMG";
				}
				ImGui::SameLine();
				if (ImGui::Button("THOMPSON", ImVec2(bw, 30))) {
					CurrentWeapon = THOMP; wptext = "THOMPSON";
				}
				ImGui::SameLine();
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.878f, 0.404f, 0.404f, 0.20f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.878f, 0.404f, 0.404f, 0.35f));
				if (ImGui::Button("NONE##wp", ImVec2(bw, 30))) {
					CurrentWeapon = NONE; wptext = "-";
				}
				ImGui::PopStyleColor(2);
				
				ImGui::Spacing();
				ImGui::TextColored(ImVec4(0.737f, 0.561f, 0.859f, 1.0f), "Scopes");
				ImGui::Separator();
				ImGui::Spacing();
				
				if (ImGui::Button("8x Scope", ImVec2(bw, 30))) {
					CurrentScope = SCOPE_8X; scptext = "8x";
				}
				ImGui::SameLine();
				if (ImGui::Button("Holo", ImVec2(bw, 30))) {
					CurrentScope = SCOPE_HOLO; scptext = "Holo";
				}
				ImGui::SameLine();
				if (ImGui::Button("Handmade", ImVec2(bw, 30))) {
					CurrentScope = SCOPE_HAND; scptext = "Handmade";
				}
				
				ImGui::Spacing();
				ImGui::TextColored(ImVec4(0.596f, 0.765f, 0.475f, 1.0f), "Barrel");
				ImGui::Separator();
				ImGui::Spacing();
				
				float bw2 = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) / 2;
				if (ImGui::Button("Silencer", ImVec2(bw2, 30))) {
					ModSILEN = true; brltext = "Silencer";
				}
				ImGui::SameLine();
				if (ImGui::Button("No Silencer", ImVec2(bw2, 30))) {
					ModSILEN = false; brltext = "None";
				}
				
				ImGui::Spacing();
				ImGui::Separator();
				ImGui::Spacing();
				
				ImGui::TextColored(ImVec4(0.671f, 0.698f, 0.749f, 1.0f), "Weapon:");
				ImGui::SameLine();
				ImGui::TextColored(ImVec4(0.878f, 0.557f, 0.337f, 1.0f), "%s", wptext.c_str());
				ImGui::SameLine();
				ImGui::TextColored(ImVec4(0.671f, 0.698f, 0.749f, 1.0f), "  Scope:");
				ImGui::SameLine();
				ImGui::TextColored(ImVec4(0.737f, 0.561f, 0.859f, 1.0f), "%s", scptext.c_str());
				ImGui::SameLine();
				ImGui::TextColored(ImVec4(0.671f, 0.698f, 0.749f, 1.0f), "  Barrel:");
				ImGui::SameLine();
				ImGui::TextColored(ImVec4(0.596f, 0.765f, 0.475f, 1.0f), "%s", brltext.c_str());
				
				ImGui::Spacing();
				
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.22f, 0.24f, 0.29f, 1.0f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.28f, 0.30f, 0.36f, 1.0f));
				if (ImGui::Button("Reset All", ImVec2(-1, 32))) {
					ModSILEN = false; CurrentScope = SCOPE_NONE; brltext = "-"; scptext = "-"; wptext = "-";
					CurrentWeapon = NONE;
					TimingScale = 1.0f; TimingOffset = 0.0f;
				}
				ImGui::PopStyleColor(2);
				
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.878f, 0.404f, 0.404f, 0.20f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.878f, 0.404f, 0.404f, 0.40f));
				ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.878f, 0.404f, 0.404f, 0.60f));
				if (ImGui::Button("Exit", ImVec2(-1, 32))) {
					done = true;
				}
				ImGui::PopStyleColor(3);
				
				ImGui::PopStyleVar();
			}
			ImGui::End();
		}
		ImGui::EndFrame();
		
		g_RGBHue += 0.5f;
		if (g_RGBHue >= 360.0f) g_RGBHue -= 360.0f;
		ImVec4 rgbColor = HSVtoRGB(g_RGBHue, 1.0f, 1.0f);
		ImGui::GetStyle().Colors[ImGuiCol_Border] = rgbColor;
		
		g_pd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
		g_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
		g_pd3dDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
		g_pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, NULL, 1.0f, 0);
		if (g_pd3dDevice->BeginScene() >= 0)
		{
			ImGui::Render();
			ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
			g_pd3dDevice->EndScene();
		}
		if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
		{
			ImGui::UpdatePlatformWindows();
			ImGui::RenderPlatformWindowsDefault();
		}
		HRESULT result = g_pd3dDevice->Present(NULL, NULL, NULL, NULL);
		if (result == D3DERR_DEVICELOST && g_pd3dDevice->TestCooperativeLevel() == D3DERR_DEVICENOTRESET)
			ResetDevice();
	}
	ImGui_ImplDX9_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
	CleanupDeviceD3D();
	::DestroyWindow(hwnd);
	::UnregisterClass(wc.lpszClassName, wc.hInstance);
	g_WorkerRunning.store(false);
	if (hThread) { WaitForSingleObject(hThread, 2000); CloseHandle(hThread); }
	return 0;
}
bool CreateDeviceD3D(HWND hWnd)
{
	if ((g_pD3D = Direct3DCreate9(D3D_SDK_VERSION)) == NULL)
		return false;
	ZeroMemory(&g_d3dpp, sizeof(g_d3dpp));
	g_d3dpp.Windowed = TRUE;
	g_d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
	g_d3dpp.BackBufferFormat = D3DFMT_UNKNOWN;
	g_d3dpp.EnableAutoDepthStencil = TRUE;
	g_d3dpp.AutoDepthStencilFormat = D3DFMT_D16;
	g_d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
	if (g_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_HARDWARE_VERTEXPROCESSING, &g_d3dpp, &g_pd3dDevice) < 0)
		return false;
	return true;
}
void CleanupDeviceD3D()
{
	if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = NULL; }
	if (g_pD3D) { g_pD3D->Release(); g_pD3D = NULL; }
}
void ResetDevice()
{
	ImGui_ImplDX9_InvalidateDeviceObjects();
	HRESULT hr = g_pd3dDevice->Reset(&g_d3dpp);
	if (FAILED(hr)) {
		ImGui_ImplDX9_CreateDeviceObjects();
		return;
	}
	ImGui_ImplDX9_CreateDeviceObjects();
}
#ifndef WM_DPICHANGED
#define WM_DPICHANGED 0x02E0
#endif
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
		return true;
	switch (msg)
	{
	case WM_SIZE:
		if (g_pd3dDevice != NULL && wParam != SIZE_MINIMIZED)
		{
			g_d3dpp.BackBufferWidth = LOWORD(lParam);
			g_d3dpp.BackBufferHeight = HIWORD(lParam);
			ResetDevice();
		}
		return 0;
	case WM_SYSCOMMAND:
		if ((wParam & 0xfff0) == SC_KEYMENU)
			return 0;
		break;
	case WM_DESTROY:
		::PostQuitMessage(0);
		return 0;
	case WM_DPICHANGED:
		if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_DpiEnableScaleViewports)
		{
			const RECT* suggested_rect = (RECT*)lParam;
			::SetWindowPos(hWnd, NULL, suggested_rect->left, suggested_rect->top, suggested_rect->right - suggested_rect->left, suggested_rect->bottom - suggested_rect->top, SWP_NOZORDER | SWP_NOACTIVATE);
		}
		break;
	}
	return ::DefWindowProc(hWnd, msg, wParam, lParam);
}
