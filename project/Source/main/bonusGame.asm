
.data

; AT残りゲーム数
ATGameCount DWORD 0

; AT状態
; 0 = AT中
; 1 = バトル中
; 2 = AT終了
ATState DWORD 2

; バトル中に敗北したか
; 0 = 敗北なし
; 1 = 1回以上敗北
ATBattleLost DWORD 0

; 最後に行ったバトルの結果
; -1 = まだ結果なし
;  0 = 敗北
;  1 = 勝利
ATBattleResult DWORD -1

.code

PUBLIC ATStart
PUBLIC ATGameEnd
PUBLIC ATAddGame
PUBLIC ATGetGame
PUBLIC ATBattleStep
PUBLIC ATGetState
PUBLIC ATGetBattleResult

EXTERN GetMakon:PROC
EXTERN MakonBattle:PROC


; =====================================
; AT開始
; 25Gに設定
; =====================================
ATStart PROC

    mov DWORD PTR [ATGameCount], 25
    mov DWORD PTR [ATState], 0
    mov DWORD PTR [ATBattleLost], 0
    mov DWORD PTR [ATBattleResult], -1

    ret

ATStart ENDP


; =====================================
; ATゲーム消化
; 戻り値
; 
; 0 = AT継続
; 1 = バトル移行
; =====================================
ATGameEnd PROC

     ; AT中以外なら何もしない
    cmp DWORD PTR [ATState], 0
    jne ATGameEnd_End

    ; ゲーム数を1減らす
    cmp DWORD PTR [ATGameCount], 0
    jle ATGameEnd_ToBattle

    dec DWORD PTR [ATGameCount]

    ; まだゲーム数が残っている
    cmp DWORD PTR [ATGameCount], 0
    jne ATGameEnd_NoBattle

ATGameEnd_ToBattle:

    ; バトル状態へ
    mov DWORD PTR [ATState], 1
    mov DWORD PTR [ATBattleLost], 0
    mov DWORD PTR [ATBattleResult], -1

    mov eax, 1
    ret

ATGameEnd_NoBattle:

    xor eax, eax
    ret

ATGameEnd_End:

    xor eax, eax
    ret

ATGameEnd ENDP


; =====================================
; ATゲーム数加算
;
; ECX = 加算するゲーム数
; =====================================
ATAddGame PROC

    ; AT中以外は加算しない
    cmp DWORD PTR [ATState], 0
    jne ATAddGameEnd

    ; 0以下は無効
    test ecx, ecx
    jle ATAddGameEnd

    add DWORD PTR [ATGameCount], ecx

ATAddGameEnd:

    mov eax, DWORD PTR [ATGameCount]
    ret

ATAddGame ENDP


; =====================================
; 残りゲーム数取得
;
; 戻り値 EAX = 残りゲーム数
; =====================================
ATGetGame PROC

    mov eax, DWORD PTR [ATGameCount]
    ret

ATGetGame ENDP



;========================================
; バトル処理
; ECX = 今回の小役ID
;
; 戻り値
;  0 = AT終了
;  1 = 次のバトルへ
;  2 = 勝利してAT継続
; -1 = 処理できない
;========================================
ATBattleStep PROC

    sub rsp, 28h

    ; 小役IDを保存
    mov DWORD PTR [rsp+20h], ecx

    ; バトル中か確認
    cmp DWORD PTR [ATState], 1
    jne ATBattleStep_Invalid

    ; 魔魂が残っているか確認
    call GetMakon

    cmp eax, 0
    jle ATBattleStep_End

    ; 小役IDを戻す
    mov ecx, DWORD PTR [rsp+20h]

    ; バトル抽選
    call MakonBattle

    ; 抽選結果確認
    cmp eax, -1
    je ATBattleStep_Invalid

    cmp eax, 1
    je ATBattleStep_Win

    ;--------------------------------
    ; 敗北
    ;--------------------------------
    mov DWORD PTR [ATBattleResult], 0
    mov DWORD PTR [ATBattleLost], 1

    ; 魔魂残数を確認
    call GetMakon

    cmp eax, 0
    jg ATBattleStep_NextBattle

    ; 魔魂がなければAT終了
    jmp ATBattleStep_End


ATBattleStep_Win:

    ;--------------------------------
    ; 勝利
    ;--------------------------------
    mov DWORD PTR [ATBattleResult], 1

    ; ATゲーム数を25Gに戻す
    mov DWORD PTR [ATGameCount], 25

    ; 即座にAT状態へ戻す
    mov DWORD PTR [ATState], 0

    ; 敗北情報をリセット
    mov DWORD PTR [ATBattleLost], 0

    ; バトル終了
    mov eax, 2
    jmp ATBattleStep_Exit


ATBattleStep_NextBattle:

    ;--------------------------------
    ; 敗北したが魔魂が残っている
    ;--------------------------------
    mov eax, 1
    jmp ATBattleStep_Exit


ATBattleStep_End:

    ;--------------------------------
    ; AT終了
    ;--------------------------------
    mov DWORD PTR [ATGameCount], 0
    mov DWORD PTR [ATState], 2

    xor eax, eax
    jmp ATBattleStep_Exit


ATBattleStep_Invalid:

    mov eax, -1


ATBattleStep_Exit:

    add rsp, 28h
    ret

ATBattleStep ENDP


;========================================
; AT状態取得
;========================================
ATGetState PROC

    mov eax, DWORD PTR [ATState]
    ret

ATGetState ENDP


;========================================
; 最後のバトル結果取得
;========================================
ATGetBattleResult PROC

    mov eax, DWORD PTR [ATBattleResult]
    ret

ATGetBattleResult ENDP

END