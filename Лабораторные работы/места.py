def состояние(вместимость, занято):
    if type(вместимость) is not int or type(занято) is not int:
        return "Ошибка"
    if not 1 <= вместимость <= 8 or not 0 <= занято <= вместимость:
        return "Ошибка"
    if занято == 0:
        return "Пусто"
    if занято == вместимость:
        return "Полон"
    return "Есть места"
