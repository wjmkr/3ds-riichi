#pragma once
#include <string>
#include <algorithm>
// Korean remains the canonical vocabulary for scoring and audio.
int language=0;
struct Translation {const char* ko;const char* en;const char* ja;};
static const Translation translations[]={
{"치  |  상대 패 선택","Chi  |  Select called tile","チー  |  牌選択"},
{"수패를 선택하세요","Choose a suited tile","数牌を選択"},
{" 치"," Chi"," チー"},
{" 이동    입력    후로    상황역    취소"," Move  Add  Meld  Yaku  Undo"," 移動  入力  副露  状況  戻る"},
{"  상황역     전환     닫기"," Yaku   Toggle   Close"," 状況役  切替  閉じる"},
{"  같은 패 묶기     결정     취소"," Group   OK   Cancel"," 同牌  決定  取消"},
{"  후로      입력     취소"," Meld   Add   Cancel"," 副露  入力  取消"},
{" 이동      선택      닫기"," Move   Select   Close"," 移動  選択  閉じる"},
{" 론 또는  쯔모를 눌러 계산하세요"," Ron or  Tsumo to score"," ロン /  ツモ で計算"},
{"SELECT+R  다음 역 목록","SELECT+R: next page","SELECT+R 次の役一覧"},
{"   마지막 손패가 화료패","  Last tile wins","  最後の牌が和了牌"},
{"치 첫 패 또는 일반패를 선택하세요","Pick first tile of chi or normal tile","チーの先頭牌か通常牌を選択"},
{"치는 가장 낮은 숫자를 선택","Chi: choose lowest tile","チーは最小の数牌"},
{"천화와 지화는 첫 쯔모만 가능","First draw only","天和・地和は最初のツモのみ"},
{"후로 후 리치 불가","Riichi requires closed hand","副露後リーチ不可"},
{"묶음을 넣을 공간이 부족합니다","No room for meld","副露の空きがありません"},
{"먼저 손패를 완성하세요","Complete your hand first","手牌を完成してください"},
{"먼저 깡을 입력하세요","Enter a kan first","先にカンを入力"},
{"표시패 포함 4장 초과","More than 4 incl. indicators","表示牌を含め4枚超過"},
{"같은 패는 4장까지","Max 4 of each tile","同じ牌は4枚まで"},
{"화료 형태 아님","Not a winning hand","和了形ではない"},
{"국사무쌍 13면대기","Kokushi 13","国士無双十三面"},
{"순정구련보등","Pure nine gates","純正九蓮宝燈"},
{"스안커 단기","Suuankou tanki","四暗刻単騎"},
{"헤아림 역만","Kazoe yakuman","数え役満"},
{"수동 계산","Manual score","手動計算"},
{"판정 결과","Score result","判定結果"},
{"패 입력","Tiles","牌入力"},
{"상황역 해제","Clear yaku","状況役解除"},
{"도움말 OFF","Hints OFF","ヒント OFF"},
{"도움말 ON","Hints ON","ヒント ON"},
{"리치 선언","Riichi","リーチ宣言"},
{"리치 없음","No riichi","リーチなし"},
{"더블리치","Double riichi","ダブルリーチ"},
{"연풍패 머리","Double wind","連風牌の雀頭"},
{"절상만관","Kiriage","切上満貫"},
{"도라표시","Dora ind.","ドラ表示"},
{"뒷표시","Ura ind.","裏表示"},
{"  돌아가기"," Back"," 戻る"},
{" 취소"," Undo"," 取消"},
{" 상황역 "," Yaku "," 状況役 "},
{"  (+1장)"," (+1)"," (+1枚)"},
{"2배역만","2x yakuman","2倍役満"},
{"배역만","x yakuman","倍役満"},
{"공탁   ","Sticks ","供託 "},
{"공탁 ","Sticks ","供託 "},
{"개 포함"," incl.","本込み"},
{"본장   ","Honba ","本場 "},
{"판수   ","Han ","翻数 "},
{"부수   ","Fu ","符数 "},
{" / 친 "," / D "," / 親 "},
{"자 ","N ","子 "},{"각 ","Each ","各 "},
{"론 ","Ron ","ロン "},
{"장  "," round ","場 "},{"가"," seat","家"},
{"구련보등","Nine gates","九蓮宝燈"},{"국사무쌍","Kokushi","国士無双"},
{"녹일색","All green","緑一色"},{"대사희","Big winds","大四喜"},
{"대삼원","Big dragons","大三元"},{"도라","Dora","ドラ"},
{"또이또이","Toitoi","対々和"},{"량페코","Ryanpeikou","二盃口"},
{"만관","Mangan","満貫"},{"멘젠쯔모","Menzen tsumo","門前清自摸和"},
{"산깡쯔","Sankantsu","三槓子"},{"산안커","Sanankou","三暗刻"},
{"삼배만","Sanbaiman","三倍満"},{"삼색동각","Triple triplets","三色同刻"},
{"삼색동순","Sanshoku","三色同順"},{"소사희","Small winds","小四喜"},
{"소삼원","Small dragons","小三元"},{"스깡쯔","Suukantsu","四槓子"},
{"스안커","Suuankou","四暗刻"},{"역 없음","No yaku","役なし"},
{"영상개화","Rinshan","嶺上開花"},{"이페코","Iipeikou","一盃口"},
{"일기통관","Ittsu","一気通貫"},{"자일색","All honors","字一色"},
{"준찬타","Junchan","純全帯么九"},{"찬타","Chanta","混全帯么九"},
{"창깡","Chankan","槍槓"},{"청노두","All terminals","清老頭"},
{"청일색","Chinitsu","清一色"},{"치또이츠","Seven pairs","七対子"},
{"탕야오","Tanyao","断么九"},{"핑후","Pinfu","平和"},
{"하네만","Haneman","跳満"},{"하저로어","Houtei","河底撈魚"},
{"해저모월","Haitei","海底摸月"},{"혼노두","Honroutou","混老頭"},
{"혼일색","Honitsu","混一色"},
{"후로","Open","副露"},{"손패","Hand","手牌"},{"치","Chi","チー"},
{"퐁","Pon","ポン"},{"밍깡","Open kan","明槓"},{"안깡","Ankan","暗槓"},
{"뒷","Ura","裏"},{"표시","Ind.","表示"},{"수동","Manual","手動"},
{"대기","Wait","待機"},{"론","Ron","ロン"},{"쯔모","Tsumo","ツモ"},
{"리치","Riichi","リーチ"},{"일발","Ippatsu","一発"},{"천화","Tenhou","天和"},
{"지화","Chiihou","地和"},{"역만","Yakuman","役満"},{"배만","Baiman","倍満"},
{"없음","Off","なし"},{"적용","On","適用"},{"조건","Rules","条件"},
{"초기화","Reset","初期化"},{"완료","Done","完了"},{"종료","Exit","終了"},
{"자풍","Seat","自風"},{"장풍","Round","場風"},{"공탁","Sticks","供託"},
{"본장","Honba","本場"},{"판"," han","翻"},{"부"," fu","符"},{"점","pt","点"},
{"동","E","東"},{"남","S","南"},{"서","W","西"},{"북","N","北"},
{"백","White","白"},{"발","Green","發"},{"중","Red","中"}
};
inline std::string localized(const std::string& s){
 if(!language)return s;
 std::string o;
 for(size_t i=0;i<s.size();){
  const Translation* best=nullptr;size_t len=0;
  for(const auto& t:translations){size_t n=std::char_traits<char>::length(t.ko);
   if(n>len&&s.compare(i,n,t.ko)==0){best=&t;len=n;}}
  if(best){o+=language==1?best->en:best->ja;i+=len;}else{o+=s[i++];}
 }
 return o;
}
