#include "texts.h"

#include "../language.h"

#include <string.h>

// tools/make_installer_letters.py draws the letters used here. Run it again after a change.
static const char *const s_Texts[][2] = {
    // Titles and buttons
    {"Your game", "ゲームディスク"},
    {"Languages", "言語"},
    {"Extras", "オプション"},
    {"Advanced", "詳細設定"},
    {"Installing", "インストール中"},
    {"Ready", "準備完了"},
    {"Your monitor", "モニター"},
    {"Problem", "エラー"},
    {"Back", "戻る"},
    {"Next", "次へ"},
    {"Install", "インストール"},
    {"Cancel", "キャンセル"},
    {"Play", "ゲーム開始"},
    {"OK", "OK"},
    {"Report a problem", "不具合を報告"},
    {"Choose...", "選択..."},
    {"On", "オン"},
    {"Off", "オフ"},
    // The disc image
    {"Choose your own disc image (.iso) of Fate/Extra CCC: the Japanese game, or the game with the English patch already in it. You can also "
     "drop the file on this window. About 1 GB is copied. After that the image is not needed any more.",
        "お手持ちの「フェイト／エクストラ CCC」のディスクイメージ（.iso）を選択してください。日本語版と、英語パッチ適用済みのものが使えます。"
        "このウィンドウにファイルをドロップすることもできます。約1GBがコピーされ、その後イメージは不要です。"},
    {"Disc image", "ディスクイメージ"},
    {"Japanese game", "日本語版"},
    {"English game", "英語版"},
    {"This disc image has only English. To switch between both languages in the game, choose the original Japanese disc image here and then the ZIP file "
     "of the English patch. You can also add Japanese later: drop the Japanese disc image on the program.",
        "このディスクイメージには英語版しか入っていません。ゲーム内で日本語にも切り替えるには、ここで元の日本語版のイメージを選び、次に英語パッチのZIPファイルを"
        "追加してください。後から日本語版のイメージをプログラムにドロップして追加することもできます。"},
    // Languages
    {"This is the Japanese game. For English, add the ZIP file of the English patch. You can then change the language in the game.",
        "日本語版です。英語でも遊ぶには、英語パッチのZIPファイルを追加してください。ゲーム内で言語を変更できるようになります。"},
    {"This is the Japanese game, but not the unchanged disc version. The English patch does not fit it. For English, use an image of the disc, or one "
     "with the patch already in it.",
        "日本語版ですが、未変更のディスク版ではないため、英語パッチは適用できません。"
        "英語で遊ぶには、ディスク版か、パッチ適用済みのイメージが必要です。"},
    {"The executable on this image cannot be read. Please choose a decrypted EBOOT.BIN of the game, which PPSSPP can write.",
        "このイメージの実行ファイルを読み込めません。PPSSPPで書き出した復号済みのEBOOT.BINを選択してください。"},
    {"English patch (.zip)", "英語パッチ（.zip）"},
    {"Download the English patch", "英語パッチをダウンロード"},
    {"Executable (EBOOT.BIN)", "実行ファイル（EBOOT.BIN）"},
    {"Chosen", "選択済み"},
    {"Nero calls you", "「奏者」の英訳"},
    {"Spelling of Meltlilith", "メルトリリスの英語表記"},
    {"Small letters for a real PSP", "PSP実機向けの小さいルビ"},
    // Extras
    {"All of this is optional.", "すべて任意です。"},
    {"HD texture pack (.zip)", "HDテクスチャパック（.zip）"},
    {"Shortcut on the desktop", "デスクトップにショートカット"},
    {"Tell me when a new version is out", "新しいバージョンをお知らせ"},
    {"Advanced...", "詳細設定..."},
    {"Files for making mods. They are written as ZIP files into the folder \"modding\" and are not needed for playing.",
        "MOD制作用のファイルです。「modding」フォルダーにZIPファイルとして書き出されます。プレイには必要ありません。"},
    {"Pictures and music (1.3 GB)", "画像と音楽（1.3GB）"},
    {"Voices (7.4 GB)", "音声（7.4GB）"},
    // The end
    {"The game is installed. \"PC SETTINGS\" in the options of the game has everything for this version. To remove the game, delete its folder. Your "
     "saves are in it too, in \"save\".",
        "インストールが完了しました。PC版の設定は、ゲーム内オプションの「PC SETTINGS」で変更できます。"
        "削除するときはゲームのフォルダーを削除してください。セーブデータも同じ場所の「save」にあります。"},
    {"The shortcut could not be made.", "ショートカットを作成できませんでした。"},
    {"Your monitor is not 16:9, the shape this game was made for. Do you want to fill the whole screen? 16:9 is recommended. You can change this "
     "later in the PC SETTINGS.",
        "お使いのモニターは16:9ではありません。画面全体に表示しますか？16:9がおすすめです。後から「PC SETTINGS」で変更できます。"},
    {"Fill the screen", "画面全体"},
    {"The web page could not be opened.", "ウェブページを開けませんでした。"},
    // While it works
    {"Installing the game's data", "ゲームデータをインストールしています"},
    {"Installing the English version", "英語版をインストールしています"},
    {"Copying the texture pack", "テクスチャパックをコピーしています"},
    {"Unpacking the pictures for modding", "MOD用の画像を書き出しています"},
    {"Unpacking the music for modding", "MOD用の音楽を書き出しています"},
    {"Unpacking the voices for modding", "MOD用の音声を書き出しています"},
    {"Unpacking the files for modding", "MOD用のファイルを書き出しています"},
    // Problems
    {"The installation was cancelled.", "インストールをキャンセルしました。"},
    {"Unpacking was cancelled.", "書き出しをキャンセルしました。"},
    {"This is not the disc image of the Japanese Fate/Extra CCC (NPJH-50505).", "日本版「フェイト／エクストラ CCC」（NPJH-50505）のディスクイメージではありません。"},
    {"This disc image is incomplete: a file of the game is missing.", "ディスクイメージが不完全です。ゲームのファイルが足りません。"},
    {"GAME.DNS on this disc image is encrypted in an unknown way. Is it an unchanged image of your game?",
        "このディスクイメージのGAME.DNSは、対応していない方法で暗号化されています。未変更のイメージですか？"},
    {"GAME.DNS cannot be read. Is it still encrypted on this disc image?", "GAME.DNSを読み込めません。暗号化されたままではありませんか？"},
    {"The data folder next to the program cannot be written to.", "プログラムと同じ場所のdataフォルダーに書き込めません。"},
    {"The disc image cannot be read to its end. It may be damaged.", "ディスクイメージを最後まで読み込めません。破損している可能性があります。"},
    {"The data could not be written. Is the drive full? The game needs about 1 GB.",
        "データを書き込めませんでした。ドライブの空き容量を確認してください。約1GB必要です。"},
    {"The data could not be written. Is the drive full? The English version needs about 130 MB.",
        "データを書き込めませんでした。ドライブの空き容量を確認してください。英語版には約130MB必要です。"},
    {"The installed data cannot be read.", "インストール済みのデータを読み込めません。"},
    {"For the Japanese version, the Japanese disc image is needed first.", "日本語版には、先に日本語版のディスクイメージが必要です。"},
    {"For the English version, please choose the disc image with the patch, or the ZIP file of the patch, instead.",
        "英語版には、パッチ適用済みのディスクイメージか、パッチのZIPファイルを選択してください。"},
    {"For the English patch, please install the original Japanese disc image first.",
        "英語パッチには、先に元の日本語版ディスクイメージのインストールが必要です。"},
    {"The English patch only fits the disc version, and the installed game is another one, such as that of the PlayStation Store.",
        "英語パッチはディスク版専用です。インストールされているのはPlayStation Store版など、別のバージョンです。"},
    {"This English patch cannot be used. It has to be version 1.0 for Fate/Extra CCC, from December 2023.",
        "この英語パッチは使用できません。2023年12月公開の「CCC」用バージョン1.0が必要です。"},
    {"This executable is still encrypted. Please choose a decrypted one.", "この実行ファイルは暗号化されています。復号済みのものを選択してください。"},
    {"This executable belongs to another version of the game. It has to be the one of the Japanese disc (NPJH-50505), unchanged.",
        "別のバージョンの実行ファイルです。日本版ディスク（NPJH-50505）の、変更されていないものが必要です。"},
    {"This file is no disc image (.iso), no decrypted executable of the game (EBOOT.BIN), no texture pack and no English patch (.zip).",
        "対応していないファイルです。ディスクイメージ（.iso）、復号済みの実行ファイル（EBOOT.BIN）、テクスチャパックか英語パッチ（.zip）を選択してください。"},
    {"This file does not belong here.", "ここでは使えないファイルです。"},
    {"The report could not be written.", "報告用のファイルを書き込めませんでした。"},
    {"The mods folder next to the program cannot be written to.", "プログラムと同じ場所のmodsフォルダーに書き込めません。"},
    {"The texture pack cannot be read to its end.", "テクスチャパックを最後まで読み込めません。"},
    {"The texture pack could not be written. Is the drive full?", "テクスチャパックを書き込めませんでした。ドライブの空き容量を確認してください。"},
    {"The files for modding could not be written. Is the drive full?", "MOD用のファイルを書き込めませんでした。ドライブの空き容量を確認してください。"},
};

const char *Texts_Get(const char *english)
{
    size_t i;
    for (i = 0; Language_Get() == LANGUAGE_JAPANESE && i < sizeof(s_Texts) / sizeof(s_Texts[0]); i++) {
        if (!strcmp(s_Texts[i][0], english))
            return s_Texts[i][1];
    }
    return english;
}
