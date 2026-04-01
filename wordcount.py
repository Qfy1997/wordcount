

if __name__=='__main__':
    word_dict={}
    with open('words','r') as f:
        data = f.readlines()
    for item in data[0].split(' '):
        if item=='':
            continue
        if item not in word_dict.keys():
            word_dict[item]=1
        else:
            word_dict[item]+=1
    word_lis=[]
    for item in word_dict:
        word_lis.append((item,word_dict[item]))
    word_lis.sort(key=lambda k: (k[1], k[0]),reverse=False)
    print(word_lis)